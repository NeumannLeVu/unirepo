""" Main file to run the search engine.
The search engine is based on the inverted index of the documents.
The inverted index is created from the xml files in the given directory.
The queries are read from the xml file and parsed to evaluate the expression.
The expression is evaluated based on the operators: AND, OR, NOT.
"""
import argparse
import json
import os
import re
from xml.dom import minidom

# Operators for the query
BINARY_OPERATORS = ["AND", "OR"]
UNARY_OPERATORS = ["NOT"]

class CInvertedIndex:
    """ Class to store the inverted index of the documents and the set of all doc_ids.
    @attributes:
        dir_path: str - path to the directory with the xml files.
        inverted_index: dict - inverted index of the documents.
        doc_ids: list - universe of all documents (id).
        xml_elements: list - xml elements to be proceed."""
    def __init__(self, dir_path: str, xml_elements=None):
        """ If the inverted index was already created it will be loaded from the file, 
        else the inverted index will be created and saved into a json file.
        @params:
            dir_path: str - path of the directory containing the xml files.
            xml_elements: list - xml elements to be proceed. If the list 
            is not provided, it will be set based on the default attributes 
            set for languages of the document directory.
        @raises:
            FileNotFoundError: if the directory path is not found.
        """
        self.dir_path = dir_path
        self.inverted_index = {}
        self.doc_ids = [] # list because we want to keep it sorted
        self.xml_elements = xml_elements or self.default_elements()
        inverted_index_file = f"utils/inverted_index_of_{self.dir_path.split('/')[-1]}.json"

        if not os.path.exists(self.dir_path):
            raise FileNotFoundError(f"Directory not found: {self.dir_path}")

        if os.path.exists(inverted_index_file):
            print(f"======= Loading Inverted Index from: {inverted_index_file} =======")
            with open(inverted_index_file, "r", encoding="utf-8") as json_file:
                data = json.load(json_file)
                self.doc_ids = data["doc_ids"]
                self.inverted_index = data["inverted_index"]
        else:
            print(f"======= Creating Inverted Index to: {inverted_index_file} =======")
            self.read_dir()
            self.sort_data()
            self.save_data(inverted_index_file)

    def default_elements(self) -> list:
        """ Set the xml elements based on the directory path.
        Default encoding for files ending with:
            - {file}_en: HD, LD, TE
            - {file}_cs: TITLE, HEAD, TEXT.

        @raises:
            ValueError: if no default encoding provided for the given directory.
        @returns:
            list of xml elements."""
        if "_en" in self.dir_path:
            return ["HD", "LD", "TE"]
        if "_cs" in self.dir_path:
            return ["TITLE", "HEAD", "TEXT"]
        raise ValueError("No default encoding provided")

    def read_dir(self) -> None:
        """ Read all the xml files from the directory and process them.
        @raises:
            AttributeError: if no document found in the xml file."""
        directory = os.listdir(self.dir_path)
        xml_files = [file for file in directory if ".xml" in file]
        processed = 0
        total_files = len(xml_files)

        print("======= Reading files =======")
        for file_name in xml_files:
            processed += 1
            file_name = os.path.join(self.dir_path, file_name)
            print(f"== file: {file_name} - {100*(processed/total_files):.2f}% ==")
            # self.read_file(file_name)
            try:
                self.read_file(file_name)
            except Exception as e:
                print(f"!!! ----- Error in file: {file_name} ----- !!!")
                print(f" {e}\n")
                continue

    def read_file(self, file_name: str) -> None:
        """ Read the xml file by extracting documents and process its content to 
        store it in the inverted index. Add the doc id to the list of all doc id.
        @params:
            file_name: str - path of the xml file to read.
        @raises:
            AttributeError: if no document found in the xml file."""
        domtree = minidom.parse(file_name)
        group = domtree.documentElement
        docs = group.getElementsByTagName("DOC")

        if not docs:
            raise AttributeError("No document found")

        for doc in docs:
            text = ""
            doc_id = doc.getElementsByTagName('DOCID')[0].firstChild.nodeValue
            # print(f"* Processing doc: {doc_id} *")
            for element in self.xml_elements:
                element = doc.getElementsByTagName(element)
                text += self.read_xml_element(element)
            words = self.text_to_words(text)
            self.put_to_inverted_index(doc_id, words)
            self.doc_ids.append(doc_id)

    def read_xml_element(self, element) -> str:
        """ Read the content of a xml element.
        @params:
            element: xml element to read.
        @returns:
            str - content of the document."""
        text = ""

        if element is not None:
            for line in element:
                if line.firstChild is not None: # the content can be empty e.g. <TEXT></TEXT>
                    text += (line.firstChild.nodeValue + "\n")
            text += "\n"
        return text

    def text_to_words(self, text: str) -> set:
        """ Convert the text to words. 
        Option for pre-processing can be added.
        @params:
            text: str - text to convert.
        @returns:
            set - words in the text."""
        words = re.findall(r'\w+', text)
        return set(words)

    def put_to_inverted_index(self, doc_id: str, words: set) -> None:
        """ Store the doc_id to the inverted index. If the word 
        is not present in the index then create a new entry.
        @params:
            doc_id: str - document id.
            words: set - set of words in the index."""

        for word in words:
            if word in self.inverted_index:
                self.inverted_index[word].add(doc_id)
                continue
            self.inverted_index[word] = {doc_id}

    def sort_data(self) -> None:
        """ Sort the posting in the inverted index and the list of all doc_ids."""
        self.doc_ids = sorted(self.doc_ids)
        self.inverted_index = {word: sorted(doc_ids) for word, doc_ids in self.inverted_index.items()}

    def save_data(self, file_name: str) -> None:
        """ Save the inverted index and the list of all doc_ids to a json file.
        @params:
            file_name: str - path of the file to save the data."""
        data = {"doc_ids": self.doc_ids,
                "inverted_index": self.inverted_index,}
        with open(file_name, "w", encoding="utf-8") as json_file:
            json.dump(data, json_file)
        print("======= Inverted Index saved =======")

    def __str__(self):
        text = "=== Inverted Index ===\n"
        for word, doc_ids in self.inverted_index.items():
            text += f"{word}: {doc_ids}\n"
        text += "\n=== All Doc IDs ===\n"
        for doc_id in self.doc_ids:
            text += f"{doc_id}\n"
        return text

class CQuery:
    """ Class to store the queries and evaluate the expression.
    @attributes:
        all_doc_ids: list - universe of all document ids.
        query_path: str - path to the xml file with queries.
        all_queries: dict - {query_id : list of query elements}.
    """
    def __init__(self, query_path: str, all_doc_ids: list):
        self.all_doc_ids = all_doc_ids
        self.query_path = query_path
        self.all_queries = self.load_queries()

    def load_queries(self) -> dict:
        """ Read the queries from the xml file.
        @raises:
            ValueError: if no query found.
        @returns:
            dict - {query_id : list of query elements}."""
        all_queries = {}
        domtree = minidom.parse(self.query_path)
        group = domtree.documentElement
        queries = group.getElementsByTagName("top")

        for query in queries:
            query_id = query.getElementsByTagName('num')
            query_text = query.getElementsByTagName('query')

            if query_id is None or query_text is None:
                raise ValueError ("No query found")
            query_id = query_id[0].firstChild.nodeValue
            query_text = query_text[0].firstChild.nodeValue

            pattern = r"\bAND\b|\bOR\b|\bNOT\b|[()]|\w+"
            query_text = re.findall(pattern, query_text)
            all_queries[query_id] = query_text
        return all_queries

    def query_parser(self, query_post: list) -> list:
        """ Parse the query and evaluate the expression.
        @params:
            query_post: list - query with posting as values.
        @returns:
            list - posting results to the query."""
        left_side = None
        right_side = None
        operator = None
        query_len = len(query_post)
        i = 0

        while i < query_len:
            element = query_post[i]
            # === special symbols/operators === #
            # if element is closing bracket, leave
            if element == ")":
                # print(f"Element ): {q[i]} -> {q}")
                return left_side, i + 1
            # if element is opening bracket, call recursion so that 
            # the expression inside the bracket is like a new expression
            if element == "(":
                # print(f"Element (: {q[i+1:]} -> {q}")
                sub_query, cnt = self.query_parser(query_post[i+1:])
                i += (cnt + 1) # +1 is for the opening bracket
                if left_side is None:
                    left_side = sub_query
                    continue
                left_side = self.eval_expression(operator, left_side, sub_query)
                continue
            # special case for not operator
            if element in UNARY_OPERATORS:
                u_operator = element
                element = query_post[i+1]
                i+=2
                if left_side is None:
                    left_side = self.eval_expression(u_operator, element)
                    continue
                right_side = self.eval_expression(u_operator, element)
                left_side = self.eval_expression(operator, left_side, right_side)
                continue
            # === end of special cases === #
            if element not in BINARY_OPERATORS and left_side is not None:
                left_side = self.eval_expression(operator, left_side, element)
            if element in BINARY_OPERATORS:
                operator = element
            if element not in BINARY_OPERATORS and left_side is None:
                left_side = element
            i += 1
        return left_side, i

    def eval_expression(self, operator: str, left: list, right=None) -> list:
        """ Evaluate the expression based on the bool operator.
        @params:
            operator: str - operator to call.
            left: list - left side of the operator.
            right: list - right side of the operator.
            Default value is None for unary operators.
        @raises:
            ValueError: if the operator is not found.
        @returns:
            list - result of the operator."""
        if operator == "AND":
            return self.query_and(left, right)
        if operator == "OR":
            return self.query_or(left, right)
        if operator == "NOT":
            return self.query_not(left)
        raise ValueError("Operator not found")

    def query_and(self, post1: list, post2: list) -> list:
        """ Implements the ntersection of two postings.
        @params:
            post1: list - first posting.
            post2: list - second posting.
        @returns:
            list - intersection of the two postings."""
        res = []
        i = j = 0
        post1_len, post2_len = len(post1), len(post2)

        if min(post1_len, post2_len) == 0:
            return res
        while i < post1_len and j < post2_len:
            post1_i = post1[i]
            post2_j = post2[j]
            if post1_i == post2_j:
                res.append(post1_i)
                i += 1
                j += 1
            if post1_i < post2_j:
                i += 1
            if post1_i > post2_j:
                j += 1
        return res

    def query_or(self, post1: list, post2: list) -> list:
        """ Implement the union of two postings.
        @params:
            post1: list - first posting.
            post2: list - second posting.
        @returns:
            list - union of the two postings."""
        res = []
        i = j = 0
        post1_len, post2_len = len(post1), len(post2)

        if post1_len == 0:
            return post2
        if post2_len == 0:
            return post1
        while i < post1_len or j < post2_len:
            if i < post1_len:
                post1_i = post1[i]
            if j < post2_len:
                post2_j = post2[j]
            if post1_i == post2_j:
                res.append(post1_i)
                i += 1
                j += 1
                continue
            if post1_i < post2_j and i < post1_len and j < post2_len or j >= post2_len and i < post1_len:
                res.append(post1_i)
                i += 1
                continue
            if post1_i > post2_j and j < post2_len and i < post1_len or i >= post1_len and j < post2_len:
                res.append(post2_j)
                j += 1
                continue
        return res

    def query_not(self, post: list) -> list:
        """ Implement the negation of a posting by subtracting 
        the posting from the universe of all doc_ids.
        @params:
            post: list - posting.
        @returns:
            list - negation of the posting."""
        res = []
        i = j = 0
        post_len = len(post)
        all_len = len(self.all_doc_ids)

        if post_len == 0:
            return self.all_doc_ids
        while i < all_len and j < post_len:
            all_i = self.all_doc_ids[i]
            post_j = post[j]
            if all_i == post_j:
                i += 1
                j += 1
                continue
            res.append(all_i)
            i += 1
        if i < all_len:
            res += self.all_doc_ids[i:]
        return res

    def __str__(self):
        text = "=== All Queries ===\n"
        for query_id, query in self.all_queries.items():
            text += f"{query_id}: {query}\n"
        return text

class CSearchEngine:
    """ Class to run the search engine. The search engine is based on the inverted index.
    Reads the queries from the xml file and evaluates the expression using CQuery parser.
    Calculates the precision and recall for the queries.
    @attributes:
        dictionary: CInvertedIndex - inverted index of the documents.
        queries: CQuery - queries to search.
        operations: list - operators to avoid when parsing query values to postings.
        results: dict - {query_id : posting}.
        labels: dict - {query_id : list of relevant doc_ids}.
    """
    def __init__(self, query_path: str, dir_path: str, label_path: str, xml_elements=None):
        self.dictionary = CInvertedIndex(dir_path, xml_elements)
        self.queries = CQuery(query_path, self.dictionary.doc_ids)
        self.operations = BINARY_OPERATORS + UNARY_OPERATORS + ["(", ")"]
        self.results = self.search_queries()
        self.labels = self.load_label(label_path)

    def convert_to_postings(self, query: list) -> list:
        """ Convert the query values to postings.
        @params:
            query: list - query to convert.
        @returns:
            list - query with postings as values."""
        operators = BINARY_OPERATORS + UNARY_OPERATORS + ["(", ")"]

        for i, element in enumerate(query):
            if element not in operators:
                postings = self.dictionary.inverted_index.get(element) or []
                query[i] = postings
        return query

    def load_label(self, label_path: str) -> dict:
        """ Load the labels from the file.
        @params:
            label_path: str - path to the file with labels.
        @returns:
            dict - {query_id : list of relevant doc_ids}."""
        labels = {}

        with open(label_path, "r", encoding="utf-8") as file:
            lines = file.readlines()
            for line in lines:
                line = line.split()
                query_id = line[0]
                doc_id = line[2]
                relevance = line[3]
                if relevance == "1":
                    if query_id in labels:
                        labels[query_id].append(doc_id)
                        continue
                    labels[query_id] = [doc_id]
        return labels

    def search_queries(self, query_ids=None) -> dict:
        """ Retrieve documents for the queries. If the query contains
        a word that is not in the inverted index, the query will be skipped.
        @params:
            query_ids: list - list of query ids to search.
            If the list is not provided, all queries will be searched.
        @returns:
            dict - {query_id : posting}."""
        queries = query_ids or self.queries.all_queries.keys()
        postings = {}

        for query_id in queries:
            query = self.queries.all_queries[query_id]
            query_post = self.convert_to_postings(query)
            result, _ = self.queries.query_parser(query_post)
            postings[query_id] = result
            # print(f"Query: {query_id} - {query}\n{result}\n")
        return postings

    def precision_and_recall(self) -> tuple:
        """ Calculate the precision and recall for the queries.
        If the precision is not available, it will be marked as 'np.nan'.
        @returns:
            tuple - (precision, recall, total_precision, total_recall)."""
        total_prec = total_rec = 0
        prec = {}
        rec = {}

        for query_id in self.queries.all_queries:
            try:
                prec[query_id] = self.query_precision(query_id)
                rec[query_id] = self.query_recall(query_id)
                total_prec += prec[query_id]
                total_rec += rec[query_id]
            except ZeroDivisionError as e:
                prec[query_id] = "np.nan"
                rec[query_id] = self.query_recall(query_id)
                print(f"{e}")
                continue
        total_prec /= len(prec)
        total_rec /= len(rec)
        return prec, rec, total_prec, total_rec

    def query_precision(self, query_id: str) -> float:
        """ Calculate the precision for the query. Precision = TP / (TP + FP), 
        where TP is the number of true positives and FP is the number of false positives.
        @params:
            query_id: str - id of the query.
        @raises:
            ZeroDivisionError: if inverted index returns no results for the query.
        @returns:
            float - precision for the query."""
        labels = set(self.labels[query_id])
        results = set(self.results[query_id])
        tp = labels & results
        fp = results - tp
        if len(tp) + len(fp) == 0:
            raise ZeroDivisionError(f"No results for the query '{query_id}'!")
        return len(tp) / (len(tp) + len(fp))

    def query_recall(self, query_id: str) -> float:
        """ Calculate the recall for the query. Recall = TP / (TP + FN), 
        where TP is the number of true positives and FN is the number of false negatives.
        @params:
            query_id: str - id of the query.
        @returns:
            float - recall for the query."""
        labels = set(self.labels[query_id])
        results = set(self.results[query_id])
        tp = labels & results
        fn = labels - tp
        return len(tp) / (len(tp) + len(fn))

    def save_results(self, file_name = "results/results.txt") -> None:
        """ Save the query id and document id pair to a plain text file.
        Save the precision and recall for each query to a separate file.
        If the precision is not available, it will be marked as 'np.nan'.
        @params:
            file_name: str - path to the file to save the results."""
        print(f"======= Saving results to: {file_name} =======")
        with open(file_name, "w", encoding="utf-8") as file:
            for query_id, result in self.results.items():
                for doc_id in result:
                    file.write(f"{query_id} 0 {doc_id} 1\n")

        file2_name = file_name.replace(".txt", "_precision_recall.csv")
        print(f"======= Saving precision and recall to: {file2_name} =======")
        with open(file2_name, "w", encoding="utf-8") as file:
            print()
            prec, rec, total_prec, total_rec = self.precision_and_recall()
            file.write("query_id,precision,recall\n")
            for query_id, query_prec in prec.items():
                query_rec = rec.get(query_id)
                if query_prec == "np.nan":
                    file.write(f"{query_id},{query_prec},{query_rec:.2f}\n")
                    continue
                file.write(f"{query_id},{query_prec:.2f},{query_rec:.2f}\n")
            file.write(f"total,{total_prec:.2f},{total_rec:.2f}")

def main():
    """ Main function to run the search engine.
    If no arguments are provided, the default training set up will be used."""
    parser = argparse.ArgumentParser()

    # Add arguments
    parser.add_argument('--default_train', help='Default training set up for the search engine (en/cs)')
    parser.add_argument('--load_docs', help='Path to the directory with the xml files with documents')
    parser.add_argument('--load_queries', help='Path to the xml file with queries')
    parser.add_argument('--load_labels', help='Path to the txt file with labels')
    parser.add_argument('--save_to', help='Path to the file to save the results')

    # Parse the arguments
    args = parser.parse_args()

    if not any(vars(args).values()):
        dir_path = "dataset/documents_en"
        query_path = "dataset/topics-train_en.xml"
        label_path = "dataset/qrels-train_en.txt"
        results_path = "results/results_en.txt"

    if args.default_train:
        if args.default_train == "en":
            dir_path = "dataset/documents_en"
            query_path = "dataset/topics-train_en.xml"
            label_path = "dataset/qrels-train_en.txt"
            results_path = "results/results_en.txt"
        if args.default_train == "cs":
            dir_path = "dataset/documents_cs"
            query_path = "dataset/topics-train_cs.xml"
            label_path = "dataset/qrels-train_cs.txt"
            results_path = "results/results_cs.txt"

    if args.load_docs:
        dir_path = args.load_docs
    if args.load_queries:
        query_path = args.load_queries
    if args.load_labels:
        label_path = args.load_labels
    if args.save_to:
        results_path = args.save_to

    search_engine = CSearchEngine(query_path, dir_path, label_path)
    search_engine.save_results(results_path)

if __name__ == "__main__":
    main()
