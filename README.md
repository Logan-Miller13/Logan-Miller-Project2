# Logan-Miller-Project2

## To compile and run c++ program:

g++ -O2 -std=c++17 main.cc

./a.out

## To run the python file (to get the graphs):

python3 graph.py

prints the graphs out in:
    - plot_k5.png
    - plot_k10.png
    - plot_k20.png
    - plot_k50.png

## Setting n, k, and the seed

All three are set at the top of my main() funcition in main.cc:
- sizes = list of n values   {100, 500, 1000, 5000, 10000, 20000}
- neighbors = list of k values   {5, 10, 20, 50}
- base_seed = random seed (default 42). It can be changed to get different random points.
- trials = number of random graphs per (n, k) (default 1)
