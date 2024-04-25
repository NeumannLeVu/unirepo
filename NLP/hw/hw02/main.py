"""
Assigment 2: Implement diacritics restoration
"""
import argparse
import lzma
import pickle
import re
from os.path import exists
from urllib.request import urlretrieve as get_url
# import keras
import matplotlib.pyplot as plt
import numpy as np
import torch
import torch.nn.functional as F
from torch import nn
from torch.utils.data import TensorDataset, DataLoader

parser = argparse.ArgumentParser()

parser.add_argument("--train", default=None, type=str, help="Path to the training dataset")
parser.add_argument("--url_train", default="https://www.gutenberg.org/cache/epub/13083/pg13083.txt", type=str, help="URL to the training dataset")
parser.add_argument("--validation", default="dataset/validation.txt", type=str, help="Path to the validation dataset")
parser.add_argument("--url_val", default="https://ufal.mff.cuni.cz/~zabokrtsky/courses/npfl124/data/diacritics-dtest.txt", type=str, help="URL to the validation dataset")
parser.add_argument("--predict", default="dataset/test.txt", type=str, help="Path to the dataset to predict")
parser.add_argument("--window_len", default=7, type=int, help="Length of the window")
parser.add_argument("--plot_name", default="plot", type=str, help="Name of the plot")
parser.add_argument("--restored_file", default="dataset/restored_test.txt", type=str, help="Name of the restored file")

class Dataset:
    """ Dataset class for diacritics restoration.
    1. Load data from the file or download it from the url
    2. Preprocess the data
    3. Create the dataset"""
    # all possible symbols
    ALPHABET = "abcdefghijklmnopqrstuvwxyz"
    DIGITS = "0123456789"
    PUNCTUATION = ".,!?-:;()[]/{…}“„'@_#+=*%<>"
    SYMBOLS = ALPHABET + ALPHABET.upper() + DIGITS + PUNCTUATION + " "
    # get words and punctuation
    PATTERN = r"(\w+|[^\w\s])"
    # diacritics
    NODIA, DIA = "acdeeinorstuuyz", "áčďéěíňóřšťúůýž"
    DIA2NODIA = str.maketrans(DIA + DIA.upper(), NODIA + NODIA.upper())
    ACUTE, NO_ACUTE = "áéíóúý", "aeiouy"
    CARON, NO_CARON = "čďěňřšťůž", "cdenrstuz"
    ACUTE_DICT, CARON_DICT = dict(zip(NO_ACUTE, ACUTE)), dict(zip(NO_CARON, CARON))

    def __init__(self, file_path, window_len, url=None, head=0, tail=0):
        self.raw_data = self.load_data(file_path, url)
        self.text_dia = self.text_nodia = ""
        self.preprocess_data(head, tail)
        self.symbols = {char: idx for idx, char in enumerate(self.SYMBOLS)}
        self.window_len = window_len
        self.data = self.create_dataset()

    def __getitem__(self, idx):
        return self.data[idx]

    def __len__(self):
        return len(self.data)

    def load_data(self, file_path: str, url: str) -> str:
        """ Load data from the file or download it from the url
        @params:
            file_path: str - path to the file
            url: str - url to the data
        @returns:
            str - data from the file"""
        if not exists(file_path):
            print("Downloading file ...")
            get_url(url, file_path)
        with open(file_path, 'r', encoding='utf-8') as file:
            return file.read()

    def preprocess_data(self, head: int, tail: int) -> None:
        """ Preprocess the data.
        1. Remove head and tail
        2. Split punctuation from words
        3. Convert diacritics to non-diacritics
        @params:
            head: int - number of lines to remove from the beginning
            tail: int - number of lines to remove from the end"""
        # remove head and tail
        if head != 0:
            text = self.raw_data.split('\n')
            self.raw_data = '\n'.join(text[head:])
        if tail != 0:
            text = self.raw_data.split('\n')
            self.raw_data = '\n'.join(text[:-tail])
        # split punctuation
        tokens = re.findall(self.PATTERN, self.raw_data)
        self.text_dia = ' '.join(tokens)
        # convert to the text without diacritics
        self.text_nodia = self.text_dia.translate(self.DIA2NODIA)

    def create_features(self, window: list, start: bool, end: bool) -> np.array:
        """ Create one hot encoding for the window as a feature.
        @params:
            window: list - list of letters
            start: bool - is the window at the beginning of the text
            end: bool - is the window at the end of the text
        @returns:
            np.array - one hot encoding of the window"""
        feature_len = len(self.symbols)
        features = np.zeros(feature_len)
        if window[0] in self.SYMBOLS:
            features[self.symbols[window[0]]] = 1
        for letter in window[1:]:
            new_features = np.zeros(feature_len)
            if letter in self.SYMBOLS:
                new_features[self.symbols[letter]] = 1
            features = np.concatenate([features, new_features])
        if start:
            to_add = np.zeros(feature_len * self.window_len - features.shape[0])
            features = np.concatenate([to_add, features])
        if end:
            to_add = np.zeros(feature_len * self.window_len - features.shape[0])
            features = np.concatenate([features, to_add])
        return features.reshape(self.window_len, -1)

    def target_class(self, letter: str) -> int:
        """ Get the target class for the letter.
        @params:
            letter: str - letter
        @returns:
            int - target class"""
        letter = letter.lower()
        if letter in self.ACUTE:
            return 1
        if letter in self.CARON:
            return 2
        return 0

    def create_dataset(self) -> TensorDataset:
        """ Create the dataset. Where each character is represented 
        by an one-hot encoded feature vector of the window length.
        @returns:
            TensorDataset - dataset"""
        feats, y = [], []
        for idx, letter in enumerate(self.text_nodia):
            if letter not in self.NODIA:
                continue
            start = end = False
            low = idx - self.window_len // 2
            if low < 0:
                low = 0
                start = True
            high = idx + self.window_len // 2 + 1
            if high > len(self.text_nodia):
                high = len(self.text_nodia)
                end = True
            window = self.text_nodia[low:high]
            feature = self.create_features(window, start, end)
            feats.append(feature)
            y.append(self.target_class(self.text_dia[idx]))
        feats, y = np.array(feats), np.array(y)
        return TensorDataset(torch.tensor(feats, dtype=torch.float32), torch.tensor(y, dtype=torch.long))

    def to_dia(self, letter: str, pred: int) -> str:
        """ Convert the letter to the diacritic letter.
        @params:
            letter: str - letter
            pred: int - target class
        @returns:
            str - diacritic letter"""
        upper = letter.isupper()
        letter = letter.lower()
        res = letter
        if pred == 1:
            if letter in self.NO_ACUTE:
                res = self.ACUTE_DICT[letter]
            elif letter in self.NO_CARON:
                res = self.CARON_DICT[letter]
        if pred == 2:
            if letter in self.NO_CARON:
                res = self.CARON_DICT[letter]
            elif letter in self.NO_ACUTE:
                res = self.ACUTE_DICT[letter]
        return res.upper() if upper else res

    def pred2text(self, preds: int) -> str:
        """ Convert the predictions to the text with diacritics.
        @params:
            preds: int - predictions
        @returns:
            str - text with diacritics"""
        res = ""
        idx = 0
        for letter in self.text_nodia:
            if letter not in self.NODIA:
                res += letter
                continue
            res += self.to_dia(letter, preds[idx])
            idx += 1
        return res

class Model:
    """ Model class for training and predicting the data.
    1. Train the model
    2. Predict the data
    3. Save the model"""
    def __init__(self, model, loss_fn, optimizer, model_path):
        self.model = model
        self.loss_fn = loss_fn
        self.optimizer = optimizer
        self.model_path = model_path

    def epoch_train(self, data_len: int, data_loader: DataLoader) -> float:
        """ One epoch training using backward propagation.
        @params:
            data_len: int - length of the data
            data_loader: DataLoader - data loader
        @returns:
            float - mean loss over the epoch"""
        run_closs = 0.
        for i, data in enumerate(data_loader):
            inputs, labels = data
            # reset the gradient
            self.optimizer.zero_grad()
            outputs = self.model(inputs)
            loss = self.loss_fn(outputs, labels)
            # update the weights
            loss.backward()
            # step forward to minimum
            self.optimizer.step()
            last_mean_loss = loss.item()
            run_closs += last_mean_loss * inputs.shape[0]
            if i % 500 == 499:
                print(f"  batch {i+1} loss: {last_mean_loss:.3f}")
        return run_closs / data_len

    def fit(self, tdata: Dataset, vdata: Dataset, max_ep=10, max_steps_from_best=10) -> tuple:
        """ Train the model on training data. 
        Validate the model after each epoch. Save the best model.
        @params:
            tdata: Dataset - training data
            vdata: Dataset - validation data
            max_ep: int - maximum number of epochs
            max_steps_from_best: int - maximum number of steps from the best model
        @returns:
            tuple - epochs, train loss, validation loss"""
        tloader = DataLoader(tdata, batch_size=128, shuffle=True)
        vloader = DataLoader(vdata, batch_size=64, shuffle=False)
        tdata_len, vdata_len = len(tdata), len(vdata)
        epochs, tloss, vloss = [], [], []
        best_vloss = 1000000.
        n_from_best = 0
        for epoch in range(max_ep):
            print(f'EPOCH {format(epoch + 1)}:')
            # Indicate training phase
            self.model.train(True)
            avg_loss = self.epoch_train(tdata_len, tloader)
            # Indicate evaluation phase
            self.model.train(False)
            # Validation performance
            _, _, avg_vloss, vacc = self.predict_data_loader(vdata_len, vloader)
            # collect values
            epochs.append(epoch)
            vloss.append(avg_vloss)
            tloss.append(avg_loss)
            print(f"TRAIN loss: {avg_loss:.3f}, VAL loss: {avg_vloss:.3f}, VAL acc: {vacc:.3f}")
            # Track best performance, and save the model's state
            if avg_vloss < best_vloss:
                print("Saving best model")
                best_vloss = avg_vloss
                torch.save(self.model.state_dict(), self.model_path)
                epochs_from_best = 0
            else:
                epochs_from_best += 1
            # early stopping
            if n_from_best > max_steps_from_best:
                print("Early stopping now")
                break
        return epochs, tloss, vloss

    def predict_data_loader(self, data_len: int, data_loader: DataLoader) -> tuple:
        """ Predict the data using the data loader.
        @params:
            data_len: int - length of the data
            data_loader: DataLoader - data loader
        @returns:
            tuple - predictions, true values, average loss, accuracy"""
        preds, y = np.zeros(data_len), np.zeros(data_len)
        run_closs = 0.0
        correct = 0
        idx = 0
        for data in data_loader:
            inputs, labels = data
            with torch.no_grad():
                outputs = self.model(inputs)
                loss = self.loss_fn(outputs, labels)
            run_closs += loss * inputs.shape[0]
            correct += (outputs.argmax(1) == labels).float().sum()
            preds[idx:(idx + inputs.shape[0])] = outputs.argmax(1).numpy()
            y[idx:(idx + inputs.shape[0])] = labels.numpy()
            idx += inputs.shape[0]
        avg_loss = run_closs / data_len
        acc = correct / data_len
        return preds, y, avg_loss, acc

    def predict(self, data: Dataset) -> tuple:
        """ Predict wrapper for the data.
        @params:
            data: Dataset - data to predict
        @returns:
            tuple - predictions, true values, average loss, accuracy"""
        data_loader = DataLoader(data, batch_size=64, shuffle=False)
        return self.predict_data_loader(len(data), data_loader)

class NN(nn.Module):
    """ Neural network model for diacritics restoration."""
    def __init__(self, input_size, ouput_size):
        super().__init__()
        self.fc3 = nn.Linear(input_size, 150)
        self.fc2 = nn.Linear(150, 75)
        self.fc1 = nn.Linear(75, 15)
        self.fco = nn.Linear(15, ouput_size)
        self.drop2 = nn.Dropout(p=0.05)
        self.drop1 = nn.Dropout(p=0.1)
  
    def forward(self, x: torch.tensor) -> torch.tensor:
        """ Forward pass through the network.
        @params:
            x: torch.tensor - input data
        @returns:
            torch.tensor - output data"""
        x = x.flatten(start_dim = 1)
        x = F.relu(self.fc3(x))
        x = self.drop1(x)
        x = F.relu(self.fc2(x))
        x = self.drop2(x)
        x = F.tanh(self.fc1(x))
        x = self.fco(x)
        return x

class FirstConvoNeuNet(nn.Module):
    def __init__(self):
        super().__init__()
        self.conv1 = nn.Conv2d(in_channels = 1, out_channels = 3, kernel_size = 3, padding=1) # 10 * 7 * 90
        self.conv1_drop = nn.Dropout2d(p=0.1)
        self.conv2 = nn.Conv2d(in_channels=3, out_channels=5, kernel_size=3) # 16 * 14 * 14
        self.fco = nn.Linear(5*7*90, 3)

    def forward(self, x):
        x = F.relu(self.conv1(x))
        # x = self.pool1(x)
        x = self.conv1_drop(x)
        x = F.relu(self.conv2(x))
        # x = self.pool2(x)
        x = x.flatten(start_dim = 1)
        x = self.fco(x)
        return x

def plot_loss(epochs, train_loss, validation_loss):
    """ Plot the training and validation loss."""
    model_name = parser.parse_args().plot_name
    epochs = np.array(epochs)
    validation_loss = np.array(validation_loss)
    plt.plot(epochs,train_loss, '.-', markersize = 10, label='Train loss')
    plt.plot(epochs,validation_loss, '.-', markersize = 10, label='Validation loss')
    plt.plot([epochs[np.argmin(validation_loss)]], [validation_loss[np.argmin(validation_loss)]],'x', color = 'red', markersize = 10, label='Best val loss')
    plt.legend()
    plt.title(f"Model perfomance: {model_name}.")
    plt.savefig(f'{model_name}.png')
    # plt.show()

def main():
    # set the parameters
    window_len = parser.parse_args().window_len
    model_path = "diacritization.model"
    restored_text_file = parser.parse_args().restored_file
    # train the model
    if not exists("diacritization.model") or parser.parse_args().train is not None:
        train_file = parser.parse_args().train
        url_train = parser.parse_args().url_train
        train_data = Dataset(train_file, window_len, url_train, head=32, tail=355)
        val_file = parser.parse_args().validation
        url_val = parser.parse_args().url_val
        val_data = Dataset(val_file, window_len, url_val)
        # model = NN(len(train_data.symbols) * window_len, 3)
        model = FirstConvoNeuNet()
        loss_fn = torch.nn.CrossEntropyLoss()
        optimizer = torch.optim.Adam(model.parameters())
        # Create model
        model = Model(model, loss_fn, optimizer, model_path)
        # Train model
        epochs, tloss, vloss = model.fit(train_data, val_data)
        plot_loss(epochs, tloss, vloss)
        # Save model
        model.model.load_state_dict(torch.load(model_path))
        with lzma.open(model_path, "wb") as model_file:
            pickle.dump(model, model_file)
    with lzma.open(model_path, "rb") as model_file:
        model = pickle.load(model_file)
    # predict the data
    if parser.parse_args().predict is not None:
        test_file = parser.parse_args().predict
        test_data = Dataset(test_file, window_len)
        preds, _, _, acc = model.predict(test_data)
        restored_text = test_data.pred2text(preds)
        restored_text += f"\n\ntest accuracy: {acc:.2f}"
        with open(restored_text_file, 'w', encoding='utf-8') as file:
            file.write(restored_text)
        print("# ============ original text ============ #")
        print(test_data.text_dia)
        print()
        print("# ============ predicted text ============ #")
        print(restored_text)

if __name__ == "__main__":
    main()
