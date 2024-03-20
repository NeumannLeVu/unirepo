"""
Topic: data sources and evaluation

a) how to evaluate machine translation?
 1) ask expert
 2) compare with human translation

examples:
—---------------------------------------------------------------------------------

EXERCISE 1: Translation evaluation
Please translate - WITHOUT USING ANY MT! - the following two sentences to Czech (or to any other language that you speak fluently): 
For most of this century it has looked as if the world’s economy was turning Japanese, with low growth, below-target inflation and rock-bottom interest rates. Today the question is how much Japan will come to look like the rest of the world. 
[from today’s Economist]
T.B.A.

My attempt: Velkou čast tohoto století to vypadalo jako kdyby se světová ekonomika měnila na japonského typu, malý růst, pod hranici cílové inflace a velmi nízkou úvěrovou sazbou. Dnešní otázka je, jak moc se bude Japonsko podobat od zbytku světa. 
Google Translate: Po většinu tohoto století to vypadalo, jako by se světová ekonomika měnila na japonskou, s nízkým růstem, inflací pod cílovou inflací a nejnižšími úrokovými sazbami. Dnes je otázkou, jak moc bude Japonsko vypadat jako zbytek světa.
—---------------------------------------------------------------------------------

EXERCISE 2: Compare arithmetic, harmonic, and geometric means

This is a pencil-and-paper exercise: For each mean (out of the three types), draw a 2D plot with quantity P on the horizontal axis and quantity R on the vertical scale, both ranging from 0 to 1, and sketch a curve corresponding to all <P,R> points whose mean is equal to 0.5 (and then do the same for mean values 0.1 and 0.9).

Arithmetic mean = (P+R)/2

Harmonic mean = 1/((1/P+1/R)/2) = 2PR/(P+R)
# intuition: inverted value of the arithmetic mean of inverted values

Geometric mean = sqrt(P*R)
# intuition: size of a square having the same area as the PxR rectangle


—---------------------------------------------------------------------------------

EXERCISE 3: The Language Data Game

Rules:
Find a a data resource for a given task and given language, fill your team ID, fill URL of the resource (or of a related publication), and move the line to “Answered tasks”
Or propose a new task for a new language (both the task and the language must be different from all already proposed tasks and languages); you can’t answer tasks proposed by your team
Scoring:
100 points for finding a data resource,
10 points for proposing a new task for which some other team finds data,
1 point for proposing a task which remains unresolved.


Pool of unanswered tasks:


proposed by Team 0, solved by Team ???: Coreference resolution in Hungarian, URL = ??? 
proposed by Team 0, solved by Team ???: Named entity recognition in German, URL = ??? 
proposed by Team 0, solved by Team ???: Automatic Speech Recognition in Marathi, URL = ??? 
proposed by Team 0, solved by Team ???: Sentiment analysis in Japanese, URL = ??? 
proposed by Team 0, solved by Team ???: Lemmatization in French, URL = ??? 
proposed by Team 0, solved by Team ???: Sentiment Analysis in Spanish, URL = ???
proposed by Team 0, solved by Team ???: Text Classification in Russian, URL = ???
proposed by Team 0, solved by Team ???: Spell-checking in Vietnamese, URL = ???
proposed by Team 0, solved by Team ???: Lemmatization in Nepali, URL = ???
proposed by Team 0, solved by Team ???: Sentiment analysis in Italian, URL = ???
proposed by Team 0, solved by Team ???: Fact-checking task dataset in Czech, URL = ??? 
proposed by Team 0, solved by Team ???: Named Entity Recognition in Chinese, URL = ???
proposed by Team 0, solved by Team ???: Arabic-German machine translation, URL = ???
proposed by Team 0, solved by Team ???: Abusive language detection in German, URL = ???
proposed by Team 0, solved by Team ???: Morpheme segmentation in Russian, URL = ???
proposed by Team 0, solved by Team ???: Machine Translation from English to Portuguese, URL = ???

Answered tasks:
"""

import re
from itertools import zip_longest

my_attempt = "Velkou čast tohoto století to vypadalo jako kdyby se světová ekonomika měnila na japonského typu, malý růst, pod hranici cílové inflace a velmi nízkou úvěrovou sazbou. Dnešní otázka je, jak moc se bude Japonsko podobat od zbytku světa."
google_attempt = "Po většinu tohoto století to vypadalo, jako by se světová ekonomika měnila na japonskou, s nízkým růstem, inflací pod cílovou inflací a nejnižšími úrokovými sazbami. Dnes je otázkou, jak moc bude Japonsko vypadat jako zbytek světa."

def word_list(file):
    return re.findall(r'\w+', file.lower())

my_attempt = word_list(my_attempt)
google_attempt = word_list(google_attempt)

# the simplest is to try to calculate the intersection over union
iou = len(set(my_attempt) & set(google_attempt)) / len(set(my_attempt) | set(google_attempt))
print(f"IoU: {iou}")

cnt = 0
for w in google_attempt:
    if w in my_attempt:
        cnt += 1

precision = cnt / len(google_attempt)
recall = cnt / len(my_attempt)

print(f"Precision: {precision}") # if google return only one correct word then precision is 1

print(f"Recall: {recall}") # if google return million most common czech words then there is a high recall 

# data resources: https://ufal.mff.cuni.cz/courses/npfl124#lectures_practicals
# https://aclanthology.org/ // customize the search for the language and the task
# https://scholar.google.com/
