#!/usr/bin/env python3
import argparse
import lzma
import os
import pickle
import sys
from typing import Optional
import urllib.request

import numpy as np
import numpy.typing as npt
import sklearn.feature_extraction
import sklearn.metrics
import sklearn.model_selection
import sklearn.preprocessing
import sklearn.svm

import re

from sklearn.svm import SVC
from sklearn.naive_bayes import GaussianNB
from sklearn.model_selection import GridSearchCV
from sklearn.pipeline import Pipeline

parser = argparse.ArgumentParser()
# These arguments will be set appropriately by ReCodEx, even if you change them.
parser.add_argument("--predict", default=None, type=str, help="Path to the dataset to predict")
parser.add_argument("--recodex", default=False, action="store_true", help="Running in ReCodEx")
parser.add_argument("--seed", default=42, type=int, help="Random seed")
# For these and any other arguments you add, ReCodEx will keep your default value.
parser.add_argument("--model_path", default="imdb_sentiment.model", type=str, help="Model path")
# TODO: Add other arguments (typically hyperparameters) as you need.


class Dataset:
    """IMDB dataset.

    This is a modified IMDB dataset for sentiment classification. The text is
    already tokenized and partially normalized.
    """
    def __init__(self,
                 name="imdb_train.txt",
                 url="https://ufal.mff.cuni.cz/~courses/npfl129/2324/datasets/"):
        if not os.path.exists(name):
            print("Downloading dataset {}...".format(name), file=sys.stderr)
            urllib.request.urlretrieve(url + name, filename="{}.tmp".format(name))
            os.rename("{}.tmp".format(name), name)

        # Load the dataset and split it into `data` and `target`.
        self.data = []
        self.target = []
        with open(name) as f_imdb:
            for line in f_imdb:
                label, text = line.split("\t", 1)
                self.data.append(text)
                self.target.append(int(label))

def load_word_embeddings(
        name="imdb_embeddings.npz",
        url="https://ufal.mff.cuni.cz/~courses/npfl129/2324/datasets/"):
    """Load word embeddings.

    These are selected word embeddings from FastText. For faster download, it
    only contains words that are in the IMDB dataset.
    """
    if not os.path.exists(name):
        print("Downloading embeddings {}...".format(name), file=sys.stderr)
        urllib.request.urlretrieve(url + name, filename="{}.tmp".format(name))
        os.rename("{}.tmp".format(name), name)

    with open(name, "rb") as f_emb:
        data = np.load(f_emb)
        words = data["words"]
        vectors = data["vectors"]
    embeddings = {word: vector for word, vector in zip(words, vectors)}
    return embeddings

def vectorize(data):
    word_embed = load_word_embeddings()
    stop_words = sklearn.feature_extraction._stop_words.ENGLISH_STOP_WORDS

    data_parsed = [re.findall(r"\w+", doc) for doc in data]
    # for every word take a vector of embeddings
    data_embedded = [[word_embed[word] for word in doc if word not in stop_words and word in word_embed] for doc in data_parsed]
    # for every document create an embedding vector by averaging all words embedding from the document
    return np.array([np.array(doc).mean(axis=0) for doc in data_embedded])

def main(args: argparse.Namespace) -> Optional[npt.ArrayLike]:
    word_embeddings = load_word_embeddings()

    if args.predict is None:
        # We are training a model.
        np.random.seed(args.seed)
        train = Dataset()

        print("Preprocessing dataset.", file=sys.stderr)
        # TODO: Preprocess the text such that you have a single vector per movie
        # review. You can experiments with different ways of pooling the word
        # embeddings: averaging, max pooling, etc. You can also try to exlucde
        # words that do not contribute much to the meaning of the sentence (stop
        # words). See `sklearn.feature_extraction.stop_words.ENGLISH_STOP_WORDS`.
        
        train_as_vectors = vectorize(train.data)
        train_x, validation_x, train_y, validation_y = sklearn.model_selection.train_test_split(
            train_as_vectors, train.target, test_size=0.25, random_state=args.seed)

        # TODO: Train a model of your choice on the given data.
        pipe1 = Pipeline([
            ("model", SVC())
        ])
        
        pipe1_grid = {
            "model__C" : np.arange(1, 20, .5),
            "model__kernel" : ['rbf', 'linear', 'poly'],
            "model__degree" : [2, 3, 4],
            "model__gamma" : ["auto", "scale"]
        }

        pipe2 = Pipeline([
            ("model", GaussianNB())
        ])
        
        pipe2_grid = {
            "model__var_smoothing" : np.arange(1e-12, 2e-9, 1e-11),
        }

        pipe = []
        pipe.append(GridSearchCV(pipe1, pipe1_grid, scoring="accuracy", verbose = 1,n_jobs=-1, cv=3))
        pipe.append(GridSearchCV(pipe2, pipe2_grid, scoring="accuracy", verbose = 1,n_jobs=-1, cv=3))
        for p in pipe:
            p.fit(train_x, train_y)

        opt_model = pipe[0]
        for p in pipe:
            if p.best_score_ > opt_model.best_score_:
                opt_model = p

        # print(f"Optimal model:", model.best_estimator_)
        print(f"Optimal model parameters: {opt_model.best_params_}")
        print(f"Optimal model validation accuracy: {opt_model.best_score_}")
        model = opt_model

        # model = sklearn.model_selection.GridSearchCV(sklearn.svm.SVC(), param_grid, scoring="accuracy", n_jobs=-1, verbose=10, cv=3)
        model.fit(train_x, train_y)

        print("Evaluation.", file=sys.stderr)
        validation_predictions = model.predict(validation_x)
        validation_accuracy = sklearn.metrics.accuracy_score(validation_y, validation_predictions)
        print("Validation accuracy {:.2f}%".format(100 * validation_accuracy))

        # Serialize the model.
        with lzma.open(args.model_path, "wb") as model_file:
            pickle.dump(model, model_file)

    else:
        # Use the model and return test set predictions.
        test = Dataset(args.predict)

        with lzma.open(args.model_path, "rb") as model_file:
            model = pickle.load(model_file)

        # TODO: Start by preprocessing the test data, ideally using the same
        # code as during training.
        test_as_vectors = vectorize(test.data)

        # TODO: Generate `predictions` with the test set predictions, either
        # as a Python list or a NumPy array.
        predictions = model.predict(test_as_vectors)
        return predictions

if __name__ == "__main__":
    args = parser.parse_args([] if "__file__" not in globals() else None)
    main(args)
