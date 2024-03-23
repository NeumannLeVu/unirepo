"""
Python code for lab01 and lab02 of the NLP course: https://ufal.mff.cuni.cz/courses/npfl124 
at the MFF CUNI in the summer semester of 2024.
"""

from collections import Counter
import re
from os.path import exists
from urllib.request import urlretrieve as get_url

def read_file(file_path = 'corpus.txt'):
    # wget https://gutenberg.org/cache/epub/2600/pg2600.txt -O corpus.txt
    if not exists(file_path):
        print("Downloading corpus...")
        get_url('https://gutenberg.org/cache/epub/2600/pg2600.txt', file_path)

    with open(file_path, 'r', encoding='utf-8') as file:
        return file.read()

class WordProbability:
    def __init__(self, corpus, smoothing=True, x=10):
        self.words = self.word_list(corpus)
        self.smoothing = smoothing
        
        self.freq = self.unigram_freq()
        self.freq2 = self.bigram_freq()

        self.freq_d = {key: value for key, value in self.freq.items()}
        self.freq2_d = {key: value for key, value in self.freq2.items()}

        self.prob = self.unigram_prob()
        self.prob2 = self.bigram_prob()

        self.prob_d = {key: value for key, value in self.prob}
        self.prob2_d = {key: value for key, value in self.prob2}

        self.W_list = None
        self.W2_list = None

    def word_list(self, file):
        return re.findall(r'\w+', file.lower())

    def unigram_freq(self):
        return Counter(self.words)
    
    def make_bigrams(self, words):
        return [(words[i], words[i+1]) for i in range(len(words)-1)]
    
    def bigram_freq(self):
        return Counter(self.make_bigrams(self.words))
    
    def unigram_prob(self, x=10):
        """
        Smoothing problem, if any p(w_i) = 0 => p(W) = 0.
        We create p(w_i) = (c(w_i) + 1) / (N + |V|). 
        Add x for words that are not in the vocabulary.
        """
        N = sum(self.freq_d.values())
        V = len(self.freq_d)
        denom = N

        if self.smoothing:
            denom += (V + x)
            probs = sorted([(word, (self.freq_d[word] + 1) / denom) for word in self.freq_d], key=lambda x: x[1], reverse=True)
            return probs
        
        probs = sorted([(word, (self.freq_d[word]) / denom) for word in self.freq_d], key=lambda x: x[1], reverse=True)
        return probs

    def bigram_prob(self, x=10):
        """
        Smoothing problem, if any p(w_i-1|w_i) = 0 => p(W) = 0.
        We create p(w_i|w_i-1) = (c(w_i-1, w_i) + 1) / (c(w_i-1) + |V|**2)
        Add x for words that are not in the vocabulary.
        """
        V = len(self.freq2_d)
        if self.smoothing:
            probs = sorted([(word, (self.freq2_d[word] + 1) / (self.freq_d[word[0]] + V + x)) for word in self.freq2_d], key=lambda x: x[1], reverse=True)
            return probs
        probs = sorted([(word, (self.freq2_d[word]) / self.freq_d[word[0]]) for word in self.freq2_d], key=lambda x: x[1], reverse=True)
        return probs
    
    def get_W(self, W):
        self.W_list = self.word_list(W)
        self.W2_list = self.make_bigrams(self.W_list)

    def get_prob_w(self, w, x):
        N = sum(self.freq.values())
        voc_size = len(self.freq_d)
        if w in self.prob_d:
            return self.prob_d[w]
        return (1 / (N + voc_size + x))

    def W_prob(self, x=10):
        if self.W_list is None:
            raise ValueError("No W_list set.")

        W_p = 1
        for w in self.W_list:
            W_p *= self.get_prob_w(w, x)
        return W_p

    def get_prob_w2(self, w, x):
        voc_size = len(self.freq2_d)
        if w in self.prob2_d:
            return self.prob2_d[w]
        return (1 / (self.get_prob_w(w[0], x) + voc_size + x))

    def W2_prob(self, x=10):
        if self.W_list is None:
            raise ValueError("No W_list set.")

        W_p = self.get_prob_w(self.W_list[0], x)
        for w in self.W2_list:
            W_p *= self.get_prob_w2(w, x)
        return W_p

def print_list_of_tuples(lst, tit=None):
    if tit is not None:
        print(tit)

    for i, item in enumerate(lst):
        print(f"{i}) {item[0]}: {item[1]:.4f}")
    print()

def main():
    # lab01
    corpus = read_file()
    wp = WordProbability(corpus)
    head = 5

    title = f"the probability of the {head} most common unigrams:"
    print_list_of_tuples(wp.prob[:head], title)

    title = f"the probability of the {head} most common bigrams:"
    print_list_of_tuples(wp.prob2[:head], title)

    # lab02
    W = "To be or not to be that is the question"
    # W = "hey nigga, yo small peepee"
    wp.get_W(W)

    title = f"the probability of unigrams of '{W}' is:"
    print(f"{title} {wp.W_prob():.4e}")
    print()

    title = f"the probability of bigrams of '{W}' is:"
    print(f"{title} {wp.W2_prob():.4e}")
    print()

if __name__ == '__main__':
    main()

# Levenshtein distance
# compare two pair of strings ld(s1, s2) / max(len(s1), 
# len(s2)) with ld(s3, s4) / max(len(s3), len(s4))