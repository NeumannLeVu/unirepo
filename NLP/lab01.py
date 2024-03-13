"""
Python code for lab 01 and lab02 of the NLP course: https://ufal.mff.cuni.cz/courses/npfl124 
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

def word_list(file):
    return re.findall(r'\w+', file.lower())

def unigram_freq(words):
    return Counter(words)

def make_bigram(words):
    return [(words[i], words[i+1]) for i in range(len(words)-1)]

def bigram_freq(words):
    bigrams = make_bigram(words)
    return Counter(bigrams)

def unigram_prob(words, x=10):
    """
    Smoothing problem, if any p(w_i) = 0 => p(W) = 0.
    We create p(w_i) = (c(w_i) + 1) / (N + |V|). 
    Add x for words that are not in the vocabulary.
    """
    freq = unigram_freq(words)
    N = sum(freq.values())
    V = len(freq)
    denom = N + V + x
    probs = sorted([(word, (freq[word] + 1) / denom) for word in freq], key=lambda x: x[1], reverse=True)
    return probs

def bigram_prob(words, x=10):
    """
    Smoothing problem, if any p(w_i-1|w_i) = 0 => p(W) = 0.
    We create p(w_i|w_i-1) = (c(w_i-1, w_i) + 1) / (c(w_i-1) + |V|**2)
    Add x for words that are not in the vocabulary.
    """
    freq = unigram_freq(words)
    freq2 = bigram_freq(words)
    V = len(freq)**2
    denom = {word: freq[word] + V + x for word in freq}
    probs = sorted([(word, (freq2[word] + 1) / denom[word[0]]) for word in freq2], key=lambda x: x[1], reverse=True)
    return probs

def print_list_of_tuples(lst, tit=None):
    if tit is not None:
        print(tit)

    for i, item in enumerate(lst):
        print(f"{i}) {item[0]}: {item[1]:.4f}")
    print()

def W_prob(W_list, uni_pd, x=10):
    W_p = 1
    N = sum(value for value in uni_pd.values())
    voc_size = len(uni_pd)
    for w in W_list:
        if (w in uni_pd):
            W_p *= uni_pd[w]
            continue
        W_p *= (1 / (N + voc_size + x)) # smoothing
    return W_p

def W2_prob(W2_list, uni_pd, bi_pd, x=10):
    W_p = uni_pd[W2_list[0][0]]
    N = sum(value for value in uni_pd.values())
    voc_size = len(uni_pd)
    for w in W2_list:
        if (w in bi_pd):
            W_p *= bi_pd[w]
            continue
        if w[0] not in uni_pd:
            p_w_i = (1 / (N + voc_size + x))
        else:
            p_w_i = uni_pd[w[0]]
        W_p *= (1 / (p_w_i + voc_size**2 + x))
    return W_p

def main():
    # lab01
    corpus = read_file()
    words = word_list(corpus)
    head = 5

    uni_p = unigram_prob(words)
    title = f"the probability of the {head} most common unigrams:"
    print_list_of_tuples(uni_p[:head], title)

    bi_p = bigram_prob(words)
    title = f"the probability of the {head} most common bigrams:"
    print_list_of_tuples(bi_p[:head], title)

    # lab02
    W = "To be or not to be that is the question"
    uni_pd = {key: value for key, value in uni_p}
    bi_pd = {key: value for key, value in bi_p}

    W_list = word_list(W)
    W_p = W_prob(W_list, uni_pd)
    print(f"The probability of unigrams of '{W}' is {W_p}")

    W2_list = make_bigram(W_list)
    W_p = W2_prob(W2_list, uni_pd, bi_pd)
    print(f"The probability of bigrams of '{W}' is {W_p}")

if __name__ == '__main__':
    main()

# Levenshtein distance
# compare two pair of strings ld(s1, s2) / max(len(s1), 
# len(s2)) with ld(s3, s4) / max(len(s3), len(s4))