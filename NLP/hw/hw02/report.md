# Report file

I wanted to use neural network to tackle this problem. I use array of features (matrix of window_len * symbols) one hot encoded. The labels consist of three options:
* no diacritic - 0
* acute - 1
* caron - 2

### NN model
At first it was challenging to find the optimal neural network architecture. The one i chose is with 2 hidden layers. As activation function I chose ReLu and Tanh (note i try all ReLu or other combinations but this one proved to be the most effective) with dropouts. You can observe the model performance on `Neural Network on test.txt.png`

I have read that the convolutional network might have decent results on this problem as it is better at identifying local patterns and context within a sequence of characters. But I was not able to implement the convolutional layers. I will leave this approach for later.

### Window length
The selection of **window length** had a significant impact on the results. I found the best window length to be in range of **(5-7)**. A too small window could not capture the complexity. On the other hand a too large window could lead to overfitting and also significantly slower performance.

### Corpus
Another important component is **a right choice of the corpus**. I tried to download my own corpus of the czech novel RUR (train.txt). The results were worse than a corpus from my previous assignment from Machine Learning (train2.txt). I wanted to try a large corpus (Bible with a size of 3 MB), but my computer could process it and froze.

### Metric
The selected metric `accuracy` showed me amazing results (93%) on the test.txt. Unfortunately I can still see random funny words like "Einstěiny" (well this is not a common word, so it is understandable, but we can find more common instances being wrongly restored). I believe we have to consider `recall` and `precision` to have a better picture. For this we would have to count the FN and FP for multi-class labels. So we can better see the missmatches for the diacritic marks. Unfortunately due to my press of time I will add this metric later.
