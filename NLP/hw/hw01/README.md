# NPFL124 Assignment 01: Documentation Retrieval

## Structure
This repository contains of following files:
* README.md
* dataset/
    - dataset of cs and en documents
    - gold data
    - document with queries
* results/ 
    - results from inverted index by given queries
* utils/
    - cache inverted index in files
* main.py
    * how to run the code
        > python3 main.py --default_train "en"/"cs"
* report.ipynb

## The instructions are as follows:
Implement the **inverted index** in a programming language of your choice. Use an associative array (hash) for the dictionary part of the index (e.g. dictionary in Python) and array/list to store the postings lists **sorted according to _DOCID_**.

Implement the algorithms for **postings intersection (the AND operator) and union (the OR operator) supporting also the NOT operator** working with the sorted postings in your inverted index. Write a query parser for processing boolean queries, the operator **precedence is imposed by parentheses _()_** where needed.

For each of the language (Czech, English), index the provided document collection (documents_cs, document_en). Use **_white spaces_ and _punctuation marks_ as word delimiters** to tokenize the text in all the documents. **No text normalization** is required. For **Czech**, index the text in the tags: `<TITLE>`, `<TEXT>`, `<HEADING>` and for **English** index the text in the tags: `<HD>`, `<LD>`, `<TE>`. Note that there might be **multiple documents in each XML file**.

Process the provided set of topics (`topics-train_cs.xml` and `topics-train_en.xml`), for each query (tag `<query>`), generate a set of documents satisfying the query, print the pairs of query IDs (tag `<num>`) and document IDs (tag `<DOCID>`) into a **plain text file** (one file per language, one query ID-doc ID pair per line, separated by a single white space).

Implement calculation of **Precision and Recall** and report the Precision and Recall scores **_for each_ query and _averages over all_ queries for each language**. Use the ground truth relevance assessments in the provided files (`qrels-train_cs.txt`, `qrels-train_en.txt`).

> [!NOTE]
> The format of the qrels files:
>
> ```<query_id> 0 <doc_id> <rel>```
> 
> `<rel>` denotes if doc_id is **relevant (rel=1) or not (rel=0)** to query_id. If the relevance assessment is missing for a particular pair of query_id and doc_id, assume the document is not relevant (rel=0).

Write a **short report** on you work including the evaluation results. Include the _report_, the _source code_ (instructions how to run it) and the _result files_ in (zip/tgz) package. Attach the package to an email and send it to pecina@ufal.mff.cuni.cz by the given deadline.

> [!TIP]
> You are allowed to use text normalization (e.g. lowercasing) but it must be described in the report and the results must be separated from the ones generated without any normalization.

> [!IMPORTANT]
> The deadline is 3rd April 2024, 23:59

## Dataset
The link to the [data](http://ufal.mff.cuni.cz/~pecina/NPFL124/A1.tgz).
> [!NOTE]
> Use the following `login`: npfl124 and `password`: 124npfl
