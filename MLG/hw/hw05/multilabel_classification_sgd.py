#!/usr/bin/env python3
import argparse

import numpy as np
import sklearn.datasets
import sklearn.metrics
import sklearn.model_selection

parser = argparse.ArgumentParser()
# These arguments will be set appropriately by ReCodEx, even if you change them.
parser.add_argument("--batch_size", default=10, type=int, help="Batch size")
parser.add_argument("--classes", default=5, type=int, help="Number of classes to use")
parser.add_argument("--data_size", default=200, type=int, help="Data size")
parser.add_argument("--epochs", default=10, type=int, help="Number of SGD training epochs")
parser.add_argument("--learning_rate", default=0.01, type=float, help="Learning rate")
parser.add_argument("--recodex", default=False, action="store_true", help="Running in ReCodEx")
parser.add_argument("--seed", default=42, type=int, help="Random seed")
parser.add_argument("--test_size", default=0.5, type=lambda x: int(x) if x.isdigit() else float(x), help="Test size")
# If you add more arguments, ReCodEx will keep them with your default values.

def sigmoid(x, w):
    return 1 / (1 + np.exp(-x @ w))

def f1(TP, FP, FN):
    return 2 * TP / (TP + FP + TP + FN)

def micro_f1(preds, targs):
    TP, FP, FN = 0, 0, 0
    for i, j in zip(targs, preds):
        for a, b in zip(i, j):
            if a == 1 and b == 1:
                TP += 1
            if a == 0 and b == 1:
                FP += 1
            if a == 1 and b == 0:
                FN += 1
    return f1(TP, FP, FN)

def macro_f1(preds, targs):
    preds = preds.T
    targs = targs.T
    f1_score = 0
    for i, j in zip(targs, preds):
        TP, FP, FN = 0, 0, 0
        for a, b in zip(i, j):
            if a == 1 and b == 1:
                TP += 1
            if a == 0 and b == 1:
                FP += 1
            if a == 1 and b == 0:
                FN += 1
        f1_score += f1(TP, FP, FN)
    return f1_score / preds.shape[0]

def main(args: argparse.Namespace) -> tuple[np.ndarray, list[tuple[float, float]]]:
    # Create a random generator with a given seed.
    generator = np.random.RandomState(args.seed)

    # Generate an artificial classification dataset.
    data, target_list = sklearn.datasets.make_multilabel_classification(
        n_samples=args.data_size, n_classes=args.classes, allow_unlabeled=False,
        return_indicator=False, random_state=args.seed)

    # TODO: The `target` is a list of classes for every input example. Convert
    # it to a dense representation (n-hot encoding) -- for each input example,
    # the target should be vector of `args.classes` binary indicators.
    target = np.array([[ 1 if i in t else 0 for i in range(args.classes)] for t in target_list])
    
    # for t, v in zip(target, target_list):
    #     print(t, v)

    # Append a constant feature with value 1 to the end of every input data.
    # Then we do not need to explicitly represent bias - it becomes the last weight.
    data = np.pad(data, [(0, 0), (0, 1)], constant_values=1)

    # Split the dataset into a train set and a test set.
    # Use `sklearn.model_selection.train_test_split` method call, passing
    # arguments `test_size=args.test_size, random_state=args.seed`.
    train_data, test_data, train_target, test_target = sklearn.model_selection.train_test_split(
        data, target, test_size=args.test_size, random_state=args.seed)

    # Generate initial model weights.
    weights = generator.uniform(size=[train_data.shape[1], args.classes], low=-0.1, high=0.1)

    for epoch in range(args.epochs):
        permutation = generator.permutation(train_data.shape[0])

        # TODO: Process the data in the order of `permutation`. For every
        # `args.batch_size` of them, average their gradient, and update the weights.
        # You can assume that `args.batch_size` exactly divides `train_data.shape[0]`.
        Xtrain = train_data[permutation]
        ytrain = train_target[permutation]
        from_ = 0

        for _ in range(int(Xtrain.shape[0]/args.batch_size)):
           to_ = from_ + args.batch_size
           batch_data, batch_target = Xtrain[from_:to_], ytrain[from_:to_]
           preds = sigmoid(batch_data, weights)
           grad = ((preds - batch_target).T @ batch_data).T / args.batch_size
           weights -= args.learning_rate * grad
           from_ = to_

        # TODO: After the SGD epoch, compute the micro-averaged and the
        # macro-averaged F1-score for both the train test and the test set.
        # Compute these scores manually, without using `sklearn.metrics`.

        train_preds = np.where(sigmoid(train_data, weights) < .5, 0, 1)
        test_preds = np.where(sigmoid(test_data, weights) < .5, 0, 1)

        train_f1_micro = micro_f1(train_preds, train_target)
        train_f1_macro = macro_f1(train_preds, train_target)
        test_f1_micro = micro_f1(test_preds, test_target)
        test_f1_macro = macro_f1(test_preds, test_target)

        print("After epoch {}: train F1 micro {:.2f}% macro {:.2f}%, test F1 micro {:.2f}% macro {:.1f}%".format(
            epoch + 1, 100 * train_f1_micro, 100 * train_f1_macro, 100 * test_f1_micro, 100 * test_f1_macro))

    return weights, [(100 * train_f1_micro, 100 * train_f1_macro), (100 * test_f1_micro, 100 * test_f1_macro)]


if __name__ == "__main__":
    args = parser.parse_args([] if "__file__" not in globals() else None)
    weights, metrics = main(args)
    print("Learned weights:",
          *(" ".join([" "] + ["{:.2f}".format(w) for w in row[:10]] + ["..."]) for row in weights.T), sep="\n")
