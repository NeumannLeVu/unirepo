#!/usr/bin/env python3
import argparse

import numpy as np
import scipy.stats

from scipy.stats import norm
import sklearn.metrics

import sklearn.datasets
import sklearn.model_selection

# this homework is a collaborated work of:

# Le Vu Neumann and Ivan Dostal

# 20a75697-8371-418a-8424-7e4851453300 a31dd0dd-9a4c-4db0-8145-90fd5ef7cb71

parser = argparse.ArgumentParser()
# These arguments will be set appropriately by ReCodEx, even if you change them.
parser.add_argument("--alpha", default=0.1, type=float, help="Smoothing parameter of our NB classifier")
parser.add_argument("--naive_bayes_type", default="gaussian", choices=["gaussian", "multinomial", "bernoulli"])
parser.add_argument("--classes", default=10, type=int, help="Number of classes")
parser.add_argument("--recodex", default=False, action="store_true", help="Running in ReCodEx")
parser.add_argument("--seed", default=72, type=int, help="Random seed")
parser.add_argument("--test_size", default=0.5, type=lambda x: int(x) if x.isdigit() else float(x), help="Test size")
# If you add more arguments, ReCodEx will keep them with your default values.

def gnb_fit(data, target, yclasses, alpha):
    mu, sigma = np.empty((yclasses, data.shape[1])), np.empty((yclasses, data.shape[1]))
    for cls in range(yclasses):
        mu[cls] = np.mean(data[target == cls], axis=0)
        sigma[cls] = np.var(data[target == cls], axis=0) + alpha
    return mu, sigma

def gnb_predict(data, ytrain, ytest, yclasses, mu, sigma):
    preds, log_prob = np.empty(data.shape[0]), np.empty(data.shape[0])
    for i, x in enumerate(data):
        posteriors = np.empty(yclasses)
        for cls in range(yclasses):
            prior = np.log(ytrain[ytrain == cls].shape[0] / ytrain.shape[0])
            likelihood = np.sum(norm.logpdf(x, mu[cls], np.sqrt(sigma[cls])))
            posteriors[cls] = (prior + likelihood)
        preds[i] = np.argmax(posteriors)
        log_prob[i] = posteriors[int(ytest[i])]
    return preds, np.sum(log_prob)

def mnb_fit(data, target, yclasses, alpha):
    prob_cls = np.empty(data.shape)
    for cls in range(yclasses):
        cls_idx = (target == cls)
        prob_feat = np.empty(data.shape[1])
        sum_all_feat = np.sum(data[cls_idx, :]) + alpha*data.shape[1]
        for j, feat in enumerate(range(data.shape[1])):
            sum_feat = np.sum(data[cls_idx, feat]) + alpha
            prob_feat[j] = sum_feat/sum_all_feat
        prob_cls[cls] = prob_feat
    return prob_cls

def mnb_predict(data, ytrain, ytest, yclasses, prob):
    preds, log_prob = np.empty(data.shape[0]), np.empty(data.shape[0])
    for i, x in enumerate(data):
        posteriors = np.empty(yclasses)
        for cls in range(yclasses):
            cnt = ytrain[(ytrain == cls)].shape[0]
            prior = np.log(cnt/ytrain.shape[0])
            likelihood = np.sum(x * np.log(prob[cls]))
            posteriors[cls] = prior + likelihood
        preds[i] = np.argmax(posteriors)
        log_prob[i] = posteriors[int(ytest[i])]
    return preds, np.sum(log_prob)

def bnb_fit(data, target, yclasses, alpha):
    prob_cls = np.empty(data.shape)
    for cls in range(yclasses):
        cls_idx = (target == cls)
        prob_feat = np.empty(data.shape[1])
        for j, feat in enumerate(range(data.shape[1])):
            num_feat = np.sum(data[cls_idx, feat] == 1) + alpha
            num_cls = np.sum(cls_idx) + 2 * alpha
            prob_feat[j] = num_feat / num_cls
        prob_cls[cls] = prob_feat
    return prob_cls

def bnb_predict(data, ytrain, ytest, yclasses, prob):
    preds, log_prob = np.empty(data.shape[0]), np.empty(data.shape[0])
    complement = 1 - prob
    for i, x in enumerate(data):
        posteriors = np.empty(yclasses)
        for cls in range(yclasses):
            prior = np.log(ytrain[(ytrain == cls)].shape[0] / ytrain.shape[0])
            likelihood = np.sum(x * np.log(prob[cls]/complement[cls]) + np.log(complement[cls]))
            posteriors[cls] = prior + likelihood
        preds[i] = np.argmax(posteriors)
        log_prob[i] = posteriors[int(ytest[i])]
    return preds, np.sum(log_prob)

def main(args: argparse.Namespace) -> tuple[float, float]:
    # Load the digits dataset.
    data, target = sklearn.datasets.load_digits(n_class=args.classes, return_X_y=True)

    # Split the dataset into a train set and a test set.
    train_data, test_data, train_target, test_target = sklearn.model_selection.train_test_split(
        data, target, test_size=args.test_size, random_state=args.seed)

    # TODO: Train a naive Bayes classifier on the train data.
    #
    # The `args.naive_bayes_type` can be one of:
    # - "gaussian": implement Gaussian NB training, by estimating mean and
    #   variance of the input features. For variance estimation use
    #     1/N * \sum_x (x - mean)^2
    #   and additionally increase all estimated variances by `args.alpha`.
    #
    #   During prediction, you can compute the probability density function
    #   of a Gaussian distribution using `scipy.stats.norm`, which offers
    #   `pdf` and `logpdf` methods, among others.
    #
    # - "multinomial": Implement multinomial NB with smoothing factor `args.alpha`.
    #
    # - "bernoulli": Implement Bernoulli NB with smoothing factor `args.alpha`.
    #   Because Bernoulli NB works with binary data, binarize the features as
    #   [feature_value >= 8], i.e., consider a feature as one iff it is >= 8,
    #   during both estimation and prediction.
    #
    # In all cases, the class prior is the distribution of the train data classes.

    if args.naive_bayes_type == "gaussian":
        # train
        mu, sigma = gnb_fit(train_data, train_target, args.classes, args.alpha)
        # predict
        preds, log_prob = gnb_predict(test_data, train_target, test_target, args.classes, mu, sigma)
    elif args.naive_bayes_type == "multinomial":
        # train
        prob = mnb_fit(train_data, train_target, args.classes, args.alpha)
        # predict
        preds, log_prob = mnb_predict(test_data, train_target, test_target,  args.classes, prob)
    elif args.naive_bayes_type == "bernoulli":
        # train
        train_data = np.where(train_data >= 8, 1, 0)
        prob = bnb_fit(train_data, train_target, args.classes, args.alpha)
        # predict
        test_data = np.where(test_data >= 8, 1, 0)
        preds, log_prob = bnb_predict(test_data, train_target, test_target, args.classes, prob)

    test_accuracy = sklearn.metrics.accuracy_score(test_target, preds)

    # TODO: Predict the test data classes, and compute
    # - the test set accuracy, and
    # - the joint log-probability of the test set, i.e.,
    #     \sum_{(x_i, t_i) \in test set} \log P(x_i, t_i).
    test_accuracy, test_log_probability = test_accuracy, log_prob

    return 100 * test_accuracy, test_log_probability


if __name__ == "__main__":
    args = parser.parse_args([] if "__file__" not in globals() else None)
    test_accuracy, test_log_probability = main(args)
    print("Test accuracy {:.2f}%, log probability {:.2f}".format(test_accuracy, test_log_probability))
