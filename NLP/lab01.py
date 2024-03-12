"""
Python code for labs 1 of the NLP course: https://ufal.mff.cuni.cz/courses/npfl124 
at the MFF CUNI in the summer semester of 2024.
"""

from collections import Counter
import re
from os.path import exists
from urllib.request import urlretrieve as get_url

def read_file(file_path = 'corpus.txt'):
    # wget https://gutenberg.org/cache/epub/2600/pg2600.txt
    if not exists(file_path):
        print("Downloading corpus...")
        get_url('https://gutenberg.org/cache/epub/2600/pg2600.txt', file_path)

    with open(file_path, 'r', encoding='utf-8') as file:
        return file.read()

def word_list(file):
    return re.findall(r'\w+', file.lower())

def unigram_freq(words):
    return Counter(words)

def bigram_freq(words):
    bigrams = [(words[i], words[i+1]) for i in range(len(words)-1)]
    return Counter(bigrams)

def unigram_prob(words):
    freq = unigram_freq(words)
    total = sum(freq.values())
    probs = sorted([(word, freq[word] / total) for word in freq], key=lambda x: x[1], reverse=True)
    return probs

def bigram_prob(words):
    freq = bigram_freq(words)
    total = sum(freq.values())
    probs = sorted([(word, freq[word] / total) for word in freq], key=lambda x: x[1], reverse=True)
    return probs

def print_list_of_tuples(lst, tit=None):
    if tit is not None:
        print(tit)

    for i, item in enumerate(lst):
        print(f"{i}) {item[0]}: {item[1]:.4f}")
    print()



def main():
    corpus = read_file()
    words = word_list(corpus)    
    
    head = 5
    uni_p = unigram_prob(words)
    print_list_of_tuples(uni_p[:head], f"the probability of the {head} most common unigrams:")

    bi_p = bigram_prob(words)
    print_list_of_tuples(bi_p[:head], f"the probability of the {head} most common bigrams:")

if __name__ == '__main__':
    main()
