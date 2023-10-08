#!/usr/bin/env python3
import argparse

import numpy as np
import sklearn.datasets
import sklearn.model_selection

parser = argparse.ArgumentParser()
# These arguments will be set appropriately by ReCodEx, even if you change them.
parser.add_argument("--recodex", default=False, action="store_true", help="Running in ReCodEx")
parser.add_argument("--seed", default=42, type=int, help="Random seed")
parser.add_argument("--test_size", default=0.1, type=lambda x: int(x) if x.isdigit() else float(x), help="Test size")
# If you add more arguments, ReCodEx will keep them with your default values.


def main(args: argparse.Namespace) -> float:
    # Load the diabetes dataset.
    dataset = sklearn.datasets.load_diabetes()

    # The input data are in `dataset.data`, targets are in `dataset.target`.

    # If you want to learn about the dataset, you can print some information
    # about it using `print(dataset.DESCR)`.

    # TODO: Append a constant feature with value 1 to the end of every input data.
    # Then we do not need to explicitly represent bias - it becomes the last weight.
    
    # print(dataset.data.shape) # check dataset size before the constant feature
    constants = np.array([[1 for i in range(dataset.data.shape[0])]])
    dataset.data = np.concatenate((dataset.data, constants.T), axis=1)
    # print(dataset.data.shape) # check dataset size before the constant feature

    # TODO: Split the dataset into a train set and a test set.
    # Use `sklearn.model_selection.train_test_split` method call, passing
    # arguments `test_size=args.test_size, random_state=args.seed`.

    # taken from my previous homework: https://gitlab.fit.cvut.cz/neumalev/unirepo/-/blob/third_semester/ML1/hw/01/notebook.ipynb?ref_type=heads
    Xtrain, Xtest, ytrain, ytest = sklearn.model_selection.train_test_split(dataset.data, dataset.target, test_size=args.test_size, random_state=args.seed)

    # TODO: Solve the linear regression using the algorithm from the lecture,
    # explicitly computing the matrix inverse (using `np.linalg.inv`).

    # let's count the weight w by minimazing the MSE: w = (X^T*X)^-1*X^T*y
    w = np.linalg.inv(Xtrain.T @ Xtrain) @ Xtrain.T @ ytrain
    # print(w)

    # TODO: Predict target values on the test set.
    
    preds = Xtest @ w
    # print(preds)

    # TODO: Manually compute root mean square error on the test set predictions.
    
    # square root of mse
    diff = ytest - preds
    mse = np.sum(np.square(diff))/diff.shape[0]
    return np.sqrt(mse)


if __name__ == "__main__":
    args = parser.parse_args([] if "__file__" not in globals() else None)
    rmse = main(args)
    print("{:.2f}".format(rmse))
