#!/usr/bin/env python3
import argparse
import lzma
import pickle
import os
import sys
import urllib.request

import numpy as np
import sklearn.linear_model
import sklearn.metrics
import sklearn.model_selection

parser = argparse.ArgumentParser()
# These arguments will be set appropriately by ReCodEx, even if you change them.
parser.add_argument("--idf", default=False, action="store_true", help="Use IDF weights")
parser.add_argument("--recodex", default=False, action="store_true", help="Running in ReCodEx")
parser.add_argument("--seed", default=45, type=int, help="Random seed")
parser.add_argument("--tf", default=False, action="store_true", help="Use TF weights")
parser.add_argument("--test_size", default=1000, type=int, help="Test set size")
parser.add_argument("--train_size", default=500, type=int, help="Train set size")
# For these and any other arguments you add, ReCodEx will keep your default value.


class NewsGroups:
    def __init__(self,
                 name="20newsgroups.train.pickle",
                 data_size=None,
                 url="https://ufal.mff.cuni.cz/~courses/npfl129/2324/datasets/"):
        if not os.path.exists(name):
            print("Downloading dataset {}...".format(name), file=sys.stderr)
            urllib.request.urlretrieve(url + name, filename="{}.tmp".format(name))
            os.rename("{}.tmp".format(name), name)

        with lzma.open(name, "rb") as dataset_file:
            dataset = pickle.load(dataset_file)

        self.DESCR = dataset.DESCR
        self.data = dataset.data[:data_size]
        self.target = dataset.target[:data_size]
        self.target_names = dataset.target_names

import re
import time

def find_terms(doc):
    return re.findall(r"\w+", doc)

def main(args: argparse.Namespace) -> float:
    # Load the 20newsgroups data.
    newsgroups = NewsGroups(data_size=args.train_size + args.test_size)

    # Create train-test split.
    train_data, test_data, train_target, test_target = sklearn.model_selection.train_test_split(
        newsgroups.data, newsgroups.target, test_size=args.test_size, random_state=args.seed)

    # TODO: Create a feature for every term that is present at least twice
    # in the training data. A term is every maximal sequence of at least 1 word character,
    # where a word character corresponds to a regular expression `\w`.

    terms = {}
    docs_terms = {}

    for i, doc in enumerate(train_data):
        doc_terms = {}
        for w in find_terms(doc):
            doc_terms[w] = doc_terms[w] + 1 if w in doc_terms else 1
            terms[w] = terms[w] + 1 if w in terms else 1
        docs_terms[i] = doc_terms
    terms = {term: count for term, count in terms.items() if count > 1}
    print(f"Number of unique terms with at least two occurrences: {len(terms)}")

    # for k, v in docs_terms.items():
    #     print(k, " -:- ")
    #     for x, y in v.items():
    #         print(x, " : ", v, end="\n")

    # TODO: For each document, compute its features as
    # - term frequency (TF), if `args.tf` is set (term frequency is
    #   proportional to counts but normalized to sum to 1);
    # - otherwise, use binary indicators (1 if a given term is present, else 0)
    #
    # Then, if `args.idf` is set, multiply the document features by the
    # inverse document frequencies (IDF), where
    # - use the variant which contains `+1` in the denominator;
    # - the IDFs are computed on the train set and then reused without
    #   modification on the test set.

    # def make_tf(data, terms):
    #     tfs = []
    #     if args.tf:
    #         for _, doc in data.items():
    #             doc_ = set(doc)
    #             tfr = np.array([doc[t] if t in doc_ else 0 for t, _ in terms.items()])
    #             tfs.append(tfr / np.sum(tfr))
    #     else:
    #         for _, doc in data.items():
    #             doc_ = set(doc)
    #             tfs.append([1 if t in doc_ else 0 for t, _ in terms.items()])
    #     return np.array(tfs)

    def make_tf(data, terms):
        tfs = np.zeros((len(data), len(terms)))
        term_indices = { k: i for i, k in enumerate(terms.keys()) }
        for i, doc in data.items():
            for term in doc:
                if term not in term_indices:
                    continue
                tfs[i, term_indices[term]] = doc[term] if args.tf else 1
            # tfs[i,:] = np.array([doc[t] if t in doc else 0 for t, _ in terms.items()])
            if args.tf:
                tfs[i,:] /= np.sum(tfs[i,:])
        return tfs


    tfs = make_tf(docs_terms, terms)



    if args.idf:
        doc_freq = np.sum(tfs > 0, axis=0)
        idfs = np.log(len(train_data) / (1 + doc_freq))
        tfs *= idfs

    # TODO: Train a `sklearn.linear_model.LogisticRegression(solver="liblinear", C=10_000)`
    # model on the train set, and classify the test set.

    clf = sklearn.linear_model.LogisticRegression(solver="liblinear", C=10_000)
    clf.fit(tfs, train_target)

    test_docs_terms = {}
    for i, doc in enumerate(test_data):
        doc_terms = {}
        for w in find_terms(doc):
            doc_terms[w] = doc_terms[w] + 1 if w in doc_terms else 1
        test_docs_terms[i] = doc_terms

    tfs_test = make_tf(test_docs_terms, terms)

    if args.idf:
        tfs_test = tfs_test * idfs

    test_preds = clf.predict(tfs_test)

    # TODO: Evaluate the test set performance using a macro-averaged F1 score.
    f1_score = sklearn.metrics.f1_score(test_target, test_preds, average='macro')
    return 100 * f1_score


if __name__ == "__main__":
    args = parser.parse_args([] if "__file__" not in globals() else None)
    f1_score = main(args)
    print("F-1 score for TF={}, IDF={}: {:.1f}%".format(args.tf, args.idf, f1_score))
