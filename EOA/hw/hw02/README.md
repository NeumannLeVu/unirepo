# EA for constrained optimizations

@author: neumalev

The goal of this homework is to implement and compare two EA-based approaches for solving constrained optimization problems. Implement multi-objective methods for evolutionary algorithms on function instances as homework in python from CTU course: https://cw.fel.cvut.cz/wiki/courses/a0m33eoa/hw/hw2. This repository contains of:
* `README.md` - you are reading it now
* `hw02.py` - a python (version 3.11.5) file with the source code of the algorithms and their functions and visualization
* `hw02.ipynb` - a jupyter notebook with report and examples
* `constraint_problems` - a repository with problem instances: https://cw.fel.cvut.cz/wiki/_media/courses/a0m33eoa/cviceni/2006_problem_definitions_and_evaluation_criteria_for_the_cec_2006_special_session_on_constraint_real-parameter_optimization.pdf
* `tests` - a repository with tests to test the MOEA methods

### Dependent libraries
If you don't have any of these libraries you will need to download them using ```pip install <package-name>``` or if you have anaconda:
* numpy: ```conda install -c conda-forge matplotlib```
* matplotlib: ```conda install -c anaconda numpy```

### Run the notebook
1. open notebook
2. select kernel (python3)
3. enter `run all` (**optional** as the notebook already contains the results and you will not have the same results as the algorithms are stochastic)
4. take a popcorn and enjoy!