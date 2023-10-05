"""
@author: neumalev
My implementation of evolutionary algorithms from the program EOA on CTU.
link: https://cw.fel.cvut.cz/wiki/courses/a0m33eoa/start 
"""

import random
import numpy as np

class LocalSearch:
    """
    Class for implementing local search with first-improving strategy on BINARY chromosomes.
    """
    def __init__(self, init, fit, per_prob, term_cond, offset=None):
        """
        Class constructor.
        Params:
            init (np.array): binary vector
            fit (str): name of a fitness function
            per_prob (float): perturbation probability on each digit in the bin vector
            term_cond (function): terminating condition
        """
        self.sol = init
        self.sol_per = init
        # calling the class method by a string param
        # https://www.adamsmith.haus/python/answers/how-to-call-a-function-by-its-name-as-a-string-in-python
        self.fit = getattr(self, fit)
        self.per_prob = per_prob
        self.term_cond = term_cond
        self.offset = offset

    def solve(self):
        """
        Implement local search algorithm.
        Return:
            Solution given by the terminating condition.
        """
        while not self.term_cond(self.sol):
            self.sol_per = self.perturbation()
            if self.fit(self.sol) < self.fit(self.sol_per):
                self.sol = self.sol_per
        return self.sol

    def one_max(self, sol):
        """
        Sum of all bits in the binary chromosome.
        Params:
            sol (np.array): binary chromosome
        """
        return np.sum(sol)

    def labs(self):
        """
        todo
        """

    def sphere(self, sol):
        """
        Sum of squares of difference between each element of chromosome and offset.
        Params:
            sol (np.array): chromosome of real numbers
        """
        return np.sum([np.square(s-o) for s, o in zip(sol, self.offset)])

    def rosenbrock(self):
        """
        todo
        """

    def perturbation(self): # hopefully correct
        """
        Flip each bit in the chromosome with a given probability.
        Inspired by https://codereview.stackexchange.com/questions/252099/random-changes-in-a-list-of-binary-numbers.
        """
        if self.per_prob == 0:
            return self.sol

        if not 0 < self.per_prob <= 1:
            raise ValueError("Probability not in range of [0;1]")
        return np.array([1 - i if random.random() < self.per_prob else i for i in self.sol])

    def bin_to_real_mapping(self):
        """
        todo
        """
