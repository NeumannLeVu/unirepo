# NPFL124 Assignment 02: Diacritic Restoration

## Structure
This repository contains of following files:
* README.md
* report.md
* dataset/
    - train texts
        - train.txt: https://www.gutenberg.org/cache/epub/13083/pg13083.txt
        - train2.txt: from course NPFL128, Machine Learning for Greenhorns
    - validation text: 
        - validation.txt: https://ufal.mff.cuni.cz/~zabokrtsky/courses/npfl124/data/diacritics-dtest.txt
    - test texts:
        - test.txt: https://ufal.mff.cuni.cz/~zabokrtsky/courses/npfl124/data/diacritics-etest.txt
        - test2.txt: own data
    - restored texts (predicted texts for test texts)
* main.py
    * how to run the code
        > python3 main.py --predict dataset/test.txt

## The instructions are as follows:
Implement a program that reads a Czech text with removed diacritics from `STDIN` and print the same text with restored diacritics to `STDOUT`.

    A possible solution: build a Czech corpus of your own (e.g. by using a few e-books or news or Wikipedia or ...) that contains at least 100k tokens (words and punctuation marks). Create a modified copy of the corpus in which all Czech diacritics is removed. Extract a mapping from words without diacritics to words with diacritics. For out-of-vocabulary words use letter-trigram language model.

Evaluate the `accuracy` of the restoration as a percentage of correct non-white characters in the output.

Evaluation datasets - 2 randomly chosen articles from vesmir.cz:
* development set
* evaluation set (to be used only for evaluation the very final version of your system!)

You can use any programming language as long as it can be compiled/executed on a Linux without too much tweaking (esp. without purchasing any license). 

> [!TIP]
> Recommended choice: Python 3.

You can use the devtest data any times you need, but you should use the **etest data for evaluation only once**.

Ideally, organize the execution of the whole experiment into a Makefile that (after typing make all) downloads your training data, as well as the development and evaluation test sets from the links above, trains the model, applies it on the development data and evaluates the accuracy.
Write a short summary (1-2 paragraphs) of the experiment and store it into a README file (txt, md, or pdf).

### Submission
Please zip the whole directory and send it by email to zabokrtsky@ufal.mff.cuni.cz by the given deadline.
Alternatively, you can submit the directory with your solution using the faculty GitLab server. Detailed information on creating and using your GitLab repository is available within the course NPFL125. For our course, the instructions are to be modified in an expectable way:
    Your project name should be "NPFL124"; the identifier should be "npfl124".
    Access to your repository should be given to Zdeněk Žabokrtský.

## Credit
I was inspired by my previous homework from the course NPFL 128 Machine Learning: assignment diacritization.
