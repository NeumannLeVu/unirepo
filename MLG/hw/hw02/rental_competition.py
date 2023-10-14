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

# my imports
from sklearn.model_selection import train_test_split, GridSearchCV
from sklearn.linear_model import LinearRegression, Ridge, SGDRegressor
from sklearn.metrics import mean_squared_error
from sklearn.compose import ColumnTransformer
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import OneHotEncoder, StandardScaler, PolynomialFeatures

# this homework is a collaborated work of:
# Le Vu Neumann and Ivan Dostal
# 20a75697-8371-418a-8424-7e4851453300 a31dd0dd-9a4c-4db0-8145-90fd5ef7cb71


parser = argparse.ArgumentParser()
# These arguments will be set appropriately by ReCodEx, even if you change them.
parser.add_argument("--predict", default=None, type=str, help="Path to the dataset to predict")
parser.add_argument("--recodex", default=False, action="store_true", help="Running in ReCodEx")
parser.add_argument("--seed", default=42, type=int, help="Random seed")
# For these and any other arguments you add, ReCodEx will keep your default value.
parser.add_argument("--model_path", default="rental_competition.model", type=str, help="Model path")


class Dataset:
    """Rental Dataset.

    The dataset instances consist of the following 12 features:
    - season (1: winter, 2: spring, 3: summer, 4: autumn)
    - year (0: 2011, 1: 2012)
    - month (1-12)
    - hour (0-23)
    - holiday (binary indicator)
    - day of week (0: Sun, 1: Mon, ..., 6: Sat)
    - working day (binary indicator; a day is neither weekend nor holiday)
    - weather (1: clear, 2: mist, 3: light rain, 4: heavy rain)
    - temperature (normalized so that -8 Celsius is 0 and 39 Celsius is 1)
    - feeling temperature (normalized so that -16 Celsius is 0 and 50 Celsius is 1)
    - relative humidity (0-1 range)
    - windspeed (normalized to 0-1 range)

    The target variable is the number of rented bikes in the given hour.
    """
    def __init__(self,
                 name="rental_competition.train.npz",
                 url="https://ufal.mff.cuni.cz/~courses/npfl129/2324/datasets/"):
        if not os.path.exists(name):
            print("Downloading dataset {}...".format(name), file=sys.stderr)
            urllib.request.urlretrieve(url + name, filename=name)

        # Load the dataset and return the data and targets.
        dataset = np.load(name)
        for key, value in dataset.items():
            setattr(self, key, value)


def col_with_categorical_features(data: np.ndarray, indicator_idxs=[]) -> list:
    """
    Find columns with nominal/categorical features - those with integer values
    """
    col_idx = []
    for idx, col in enumerate(data.T):
        if all([x.is_integer() for x in col]) and idx not in indicator_idxs:
            col_idx.append(idx)
    return col_idx

def main(args: argparse.Namespace) -> Optional[npt.ArrayLike]:
    if args.predict is None:
        # We are training a model.
        np.random.seed(args.seed)
        train = Dataset()

        # TODO: Train a model on the given dataset and store it in `model`.

        # split the dataset into three independent sets [train, test] 
        # we will be using cross-validation technique for hyper-parameter tunning
        random_seed = args.seed
        Xtrain, Xtest, ytrain, ytest = train_test_split(train.data, train.target, test_size=.2, random_state=random_seed)

        # preprocessing
        # prepare columns with diffenrent type of features
        indicator_col = [4, 6] # this column is given by the knowledge of the programator
        one_hot_encoded_col = col_with_categorical_features(Xtrain, indicator_col)
        linear_col = list(set(range(Xtrain.shape[1])) - set(indicator_col) - set(one_hot_encoded_col)) # feeling ashamed rn

        # one-hot encoding on categorical features
        prep1 = ColumnTransformer(
            transformers = [("one_hot_encoding", OneHotEncoder(sparse_output = False, handle_unknown="ignore"), one_hot_encoded_col)],
            remainder = "passthrough"
        )
        # one-hot encoding on categorical features
        # standardize linear features
        prep2 = ColumnTransformer(
            transformers = [
                ("one_hot", OneHotEncoder(sparse_output = False, handle_unknown="ignore"), one_hot_encoded_col),
                ("standardization", StandardScaler(), linear_col)
            ],
            remainder = "passthrough"
        )

        # building pipelines
        # linear regresion model        
        pipe1 = Pipeline([
            ("preprocessing", "passthrough"),
            ("poly", PolynomialFeatures()),
            ("model", LinearRegression())
        ])
        pipe1_grid = [{"preprocessing" : ["passthrough", prep1, prep2],
                       "poly__degree": [1,2,3],
                       "poly__include_bias": [False]}]
        # ridge regression model - use l2 penalization on weights
        pipe2 = Pipeline([
            ("preprocessing", "passthrough"),
            ("poly", PolynomialFeatures()),
            ("model", Ridge())
        ])
        pipe2_grid = [{"preprocessing" : ["passthrough", prep1, prep2],
                       "model__alpha": [.001, .01, .1, 1],
                       "poly__degree": [1,2,3],
                       "poly__include_bias": [False]}]        
        # SGD regression
        pipe3 = Pipeline([
            ("preprocessing", "passthrough"),
            ("poly", PolynomialFeatures(include_bias=False)),
            ("model", SGDRegressor())
        ])
        pipe3_grid = [{"preprocessing" : ["passthrough", prep1, prep2],
                       "model__penalty": ["l2", "l1", "elasticnet"],
                       "model__alpha": [.05, .1,],
                       "model__learning_rate": ["invscaling", "adaptive"],
                       "poly__degree": [2,3],
                       "poly__include_bias": [False]}]

        # list of pipes from the models with the best score
        pipe = []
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
        print(f"Optimal pipe RMSE on the test set: {mean_squared_error(ytest, opt_model.predict(Xtest), squared=False)}")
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