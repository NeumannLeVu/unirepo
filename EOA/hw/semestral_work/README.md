# Warehouse Allocation Problem

@author: neumalev

## Problem description

A company serves a group of geographically distributed customers, where each demands a certain amount of goods to buy. To cover all the customers efficiently, the company decides to build a network of warehouses. There are a number of locations where to open the warehouses, each location having its capacity.

The goal is to assign customers to warehouses so that the customers are served in the most efficient way. 

For more details: https://cw.fel.cvut.cz/wiki/courses/a0m33eoa/semestral_tasks/warehouse_layout

This repository contains of:
* `README.md` - you are reading it now
* `src.py` - a python (version 3.11.6) file with the source code of the algorithms and their functions, parser and visualization
* `report.ipynb` - a jupyter notebook with report and examples
* `dataset` - a repository with warehouse instances
* `presentation.pdf` - a brief presentation containing comparision of results with my colleague

### Dependent libraries
If you don't have any of these libraries you will need to download them using ```pip install <package-name>``` or if you have anaconda:
* numpy: ```conda install -c conda-forge matplotlib```
* matplotlib: ```conda install -c anaconda numpy```
* pandas: ```conda install -c anaconda pandas```

### Run the notebook
1. open notebook
2. select kernel (python3)
3. enter `run all` (**optional** as the notebook already contains the results and you will not have the results as the algorithms are stochastic)
