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

from sklearn.model_selection import train_test_split, GridSearchCV
from sklearn.compose import ColumnTransformer
from sklearn.preprocessing import MinMaxScaler, StandardScaler, PolynomialFeatures
from sklearn.pipeline import Pipeline
from sklearn.linear_model import LogisticRegression, RidgeClassifier, SGDClassifier, PassiveAggressiveClassifier
from sklearn.metrics import accuracy_score

# this homework is a collaborated work of:
# Le Vu Neumann and Ivan Dostal
# 20a75697-8371-418a-8424-7e4851453300 a31dd0dd-9a4c-4db0-8145-90fd5ef7cb71

parser = argparse.ArgumentParser()
# These arguments will be set appropriately by ReCodEx, even if you change them.
parser.add_argument("--predict", default=None, type=str, help="Path to the dataset to predict")
parser.add_argument("--recodex", default=False, action="store_true", help="Running in ReCodEx")
parser.add_argument("--seed", default=42, type=int, help="Random seed")
# For these and any other arguments you add, ReCodEx will keep your default value.
parser.add_argument("--model_path", default="thyroid_competition.model", type=str, help="Model path")


class Dataset:
    """Thyroid Dataset.

    The dataset contains real medical data related to thyroid gland function,
    classified either as normal or irregular (i.e., some thyroid disease).
    The data consists of the following features in this order:
    - 15 binary features
    - 6 real-valued features

    The target variable is binary, with 1 denoting a thyroid disease and
    0 normal function.
    """
    def __init__(self,
                 name="thyroid_competition.train.npz",
                 url="https://ufal.mff.cuni.cz/~courses/npfl129/2324/datasets/"):
        if not os.path.exists(name):
            print("Downloading dataset {}...".format(name), file=sys.stderr)
            urllib.request.urlretrieve(url + name, filename=name)

        # Load the dataset and return the data and targets.
        dataset = np.load(name)
        for key, value in dataset.items():
            setattr(self, key, value)


def main(args: argparse.Namespace) -> Optional[npt.ArrayLike]:
    if args.predict is None:
        # We are training a model.
        np.random.seed(args.seed)
        train = Dataset()

        # TODO: Train a model on the given dataset and store it in `model`.
        Xtrain, Xtest, ytrain, ytest = train_test_split(train.data, train.target, test_size=.8, random_state=args.seed)

        # preprocessing
        binary_idx = [i for i in range(Xtrain.shape[1]) if np.array_equal(np.unique(Xtrain[:,i]), np.array([0., 1.]))]
        real_val_idx = list(set(list(range(Xtrain.shape[1]))) - set(binary_idx))

        # no preprocessing
        # minmax scaling
        prep1 = ColumnTransformer(
            transformers = [("minmax", MinMaxScaler(), real_val_idx),],
            remainder = "passthrough"
        )
        # standard scaling
        prep2 = ColumnTransformer(
            transformers = [("standard", StandardScaler(), real_val_idx),],
            remainder = "passthrough"
        )

        # print(Xtrain.shape)
        # the shape of Xtrain is (754, 21), therefore n_samples > n_features
        # RidgeClassifier
        pipe0 = Pipeline(
            [("preprocessing", "passthrough"),
             ("poly", PolynomialFeatures()),
             ("model", RidgeClassifier())]
        )
        pipe0_grid = [
            {"preprocessing" : ["passthrough", prep1, prep2],
             "poly__degree": [1,2,3],
             "poly__include_bias": [False],
             "model__alpha": [0.0005, 0.001, 0.005, 0.01, 0.05, 0.1, 1],
             "model__class_weight": ["balanced", None],}
        ]

        # LogisticRegression
        pipe1 = Pipeline([
            ("preprocessing", "passthrough"),
            ("poly", PolynomialFeatures()),
            ("model", LogisticRegression())]
        )
        pipe1_grid = [
            {"preprocessing" : ["passthrough", prep1, prep2],
             "poly__degree": [1,2,3],
             "poly__include_bias": [False],
             "model__penalty": ["l2", None], 
             "model__C": np.append(np.arange(0.0001, 0.001, 0.0001), np.arange(0.001, 0.1, 0.01)).tolist(),
             "model__class_weight": ["balanced", None],
             "model__solver": ["lbfgs", "newton-cg", "newton_cholesky"],
             "model__verbose": [1], 
             "model__n_jobs": [-1]},
            
            {"preprocessing" : ["passthrough", prep1, prep2],
             "poly__degree": [1,2,3],
             "poly__include_bias": [False],
             "model__penalty": ["l2", "l1"], 
             "model__C": [0.001, 0.01, 0.1, 1],
             "model__class_weight": ["balanced", None],
             "model__random_state": ["True"],
             "model__solver": ["liblinear"],
             "model__verbose": [1], 
             "model__n_jobs": [-1]},
        ]

        # SGDClassifier
        pipe2 = Pipeline(
            [("preprocessing", "passthrough"),
             ("poly", PolynomialFeatures()),
             ("model", SGDClassifier())]
        )
        pipe2_grid = [
            {"preprocessing" : ["passthrough", prep1, prep2],
             "poly__degree": [1,2,3],
             "poly__include_bias": [False],
             "model__loss": ["hinge", "log_loss", "squared_hinge", "perceptron"], # Perceptron
             "model__penalty": ["l2", "l1", None], 
             "model__alpha": [0, 0.001, 0.01, 0.1, 1, 10],
             "model__learning_rate": ["optimal", "invscaling", "adaptive"],
             "model__class_weight": ["balanced", None],
             "model__verbose": [1], 
             "model__n_jobs": [-1]},
        ]

        # PassiveAggressiveClassifier 
        pipe3 = Pipeline(
            [("preprocessing", "passthrough"),
             ("poly", PolynomialFeatures()),
             ("model", PassiveAggressiveClassifier())]
        )
        pipe3_grid = [
            {"preprocessing" : ["passthrough", prep1, prep2],
             "poly__degree": [1,2,3],
             "poly__include_bias": [False],
             "model__C": [0.001, 0.01, 0.1, 1],
             "model__class_weight": ["balanced", None],
             "model__verbose": [1], 
             "model__n_jobs": [-1]}
        ]

        # list of pipes from the models with the best score
        pipe = []
        pipe.append(GridSearchCV(pipe0, pipe0_grid, verbose = 1,n_jobs=-1))
        pipe.append(GridSearchCV(pipe1, pipe1_grid, verbose = 1,n_jobs=-1))
        pipe.append(GridSearchCV(pipe2, pipe2_grid, verbose = 1,n_jobs=-1))
        pipe.append(GridSearchCV(pipe3, pipe3_grid, verbose = 1,n_jobs=-1))
        for p in pipe:
            p.fit(Xtrain, ytrain)

        # choose the optimal model - with the highest score
        opt_model = pipe[0]
        for p in pipe:
            if p.best_score_ > opt_model.best_score_:
                opt_model = p
        print(f"Optimal pipe parameters: {opt_model.best_params_}")
        print(f"Optimal pipe validation accuracy: {opt_model.best_score_}")
        print(f"Optimal pipe accuracy on the test set: {accuracy_score(ytest, opt_model.predict(Xtest))}")
        model = opt_model

        # Serialize the model.
        with lzma.open(args.model_path, "wb") as model_file:
            pickle.dump(model, model_file)

    else:
        # Use the model and return test set predictions, either as a Python list or a NumPy array.
        test = Dataset(args.predict)

        with lzma.open(args.model_path, "rb") as model_file:
            model = pickle.load(model_file)

        # TODO: Generate `predictions` with the test set predictions.
        predictions = model.predict(test.data)

        return predictions


if __name__ == "__main__":
    args = parser.parse_args([] if "__file__" not in globals() else None)
    main(args)
