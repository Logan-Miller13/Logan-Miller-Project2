/**
 *    @file: main.cc
 *    @author: Logan Miller
 *    @date: December 03, 2026
 *    @brief: Program that computes running times for A* and Dijkstra's then outputs the results for graphing
 */

#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <random>
#include <utility>
#include <algorithm>
#include <queue>
#include <limits>
#include <fstream>
#include <chrono>
using namespace std;

//structure for point/coordinate (x, y)
struct Point {
    double x;
    double y;
};

//structure for edges that hold the index of the neighbor and the weight of the edge
struct Edge {
    int to_nbr;
    double weight;
};

//structure for the graph
struct Graph{
    int n; //num of nodes in the graph
    vector <Point> points; //coordinate of a node
    vector<vector<Edge>> adj; //storing all the edges leaving a node

};

//acts like a constructor to make the graph
Graph makeGraph(vector<Point>& points){
    Graph g; //make instance of the graph
    //set values
    g.n = points.size();
    g.points = points;
    g.adj.resize(g.n); //there needs to be an empty list per node
    return g;
}
/**
 * @brief funciton to add a undirected edge
 * 
 * @param g the graph
 * @param u one node
 * @param v the other node
 * @param w weight of edge
 */
void addEdge(Graph& g, int u, int v, double w) {
    g.adj[u].push_back({v, w});
    g.adj[v].push_back({u, w});
}

/**
 * @brief this function creates random points with a given n
 * 
 * @param n the given size
 * @param seed a fixed seed
 * @return vector<Point> returns the vector of the random points
 */
vector<Point> make_points(int n, unsigned seed){
    mt19937 rnd(seed);
    uniform_real_distribution<double> rnd_point(0.0, 100.0);
    vector<Point> pts(n);
    for(size_t i = 0; i < pts.size(); i++){
        pts[i].x = rnd_point(rnd);
        pts[i].y = rnd_point(rnd);
    }
    return pts;
}

/**
 * @brief Euclidean distance between two points
 * 
 * @param x variable for a point
 * @param y variable for a point
 * @return the distance as a double
 */
double e_dist(Point x, Point y){
    double dx = x.x - y.x;
    double dy = x.y - y.y;
    double sq_x = dx * dx;
    double sq_y = dy * dy;
    return sqrt(sq_x + sq_y);
}
/**
 * @brief builds the undirected graph
 * 
 * @param pts points for the graph
 * @param k number of nearest neighbors per point
 * @return Graph the built graph
 */
Graph buildGraph(vector<Point>& pts, int k){
    //create all conatiners for funciton 
    Graph g = makeGraph(pts);
    vector<pair<int, int>> edges;
    vector<pair<double, int>> canidadtes;
    for (int i = 0; i < g.n; i++) { //loop to find the neighbors
        canidadtes.clear(); //empty the list so you are only storing the neighbors for that point

        //collect (distance, index) for every other point
        for (int j = 0; j < g.n; j++) { //measure all the distances
            if (j != i) {// skip itseld
                canidadtes.push_back(make_pair(e_dist(pts[i], pts[j]), j));
            }
        }

        // Now pick the closest ones
        int num_of_neigbors = min(k, g.n - 1);
        //sort only the closest num_of_neightbors so they are in the front
        partial_sort(canidadtes.begin(), canidadtes.begin() + num_of_neigbors, canidadtes.end());
        //loop to record the nearest neightbors
        for (int m = 0; m < num_of_neigbors; m++) {
            int v = canidadtes[m].second;
            edges.push_back(make_pair(min(i, v), max(i, v)));
        }
    }
    //find all repeat edges and then remove them
    sort(edges.begin(), edges.end());
    edges.erase(unique(edges.begin(), edges.end()), edges.end());
    //put all the wanted edges into the adj list
    for (int m = 0; m < (int)edges.size(); m++) {
        int u = edges[m].first;
        int v = edges[m].second;
        // addEdge stores it in both directions (u -> v and v -> u),
        // with the Euclidean distance as the weight
        addEdge(g, u, v, e_dist(pts[u], pts[v]));
    }

    return g;
}
/**
 * @brief checks if point a comes before point b in order stated in handout
 *
 * @param a first point
 * @param b second point
 * @return true if a is smaller than b
 */
bool is_less(Point& a, Point& b){
    bool less = false;
    if (a.x < b.x || (a.x == b.x && a.y < b.y)){
        less = true;
    }
    return less;
}
/**
 * @brief picks the source s and the target t
 *
 * @param pts the points of the graph
 * @return pair<int, int> (s, t) as node indices
 */
pair<int, int> pickSourceTarget(vector<Point>& pts) {
    int s = 0;
    int t = 0;
    for (int i = 1; i < (int)pts.size(); i++) {
        if (is_less(pts[i], pts[s])) s = i; // found a smaller point
        if (is_less(pts[t], pts[i])) t = i; // found a larger point
    }
    return make_pair(s, t);
}

/**
 * @brief funciton that does dijkstras algorithm
 * 
 * @param g the graph
 * @param s the source
 * @param t the target
 * @return double with the shortest path distance
 */
double dijkstra(Graph& g, int s, int t) {
    const double INF = numeric_limits<double>::infinity();
    vector<double> smallestWeight(g.n, INF);   // set them all to infinity
    vector<bool> weightFound(g.n, false);

    // min-heap that the top is always the smallest distance
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> heap;

    smallestWeight[s] = 0.0;//d[s] = 0
    heap.push(make_pair(0.0, s));

    while (!heap.empty()) {
        int v = heap.top().second;//closest unfinished node
        heap.pop();

        if (weightFound[v]) continue;//already finished 
        weightFound[v] = true;

        if (v == t) return smallestWeight[t];//stop when t is extracted

        //relax only v's neighbors
        for (int i = 0; i < (int)g.adj[v].size(); i++) {
            int z = g.adj[v][i].to_nbr;
            double w = g.adj[v][i].weight;
            if (smallestWeight[v] + w < smallestWeight[z]) {
                smallestWeight[z] = smallestWeight[v] + w;
                heap.push(make_pair(smallestWeight[z], z));
            }
        }
    }
    return INF;//went through the whole heap and didnt find it
}
/**
 * @brief funciton that does A* algorithm
 * 
 * @param g the graph
 * @param s the source
 * @param t the target
 * @return double with the shortest path distance
 */
double aStar(Graph& g, int s, int t) {
    const double INF = numeric_limits<double>::infinity();
    vector<double> smallestWeight(g.n, INF);//best known distance from s to u
    vector<bool> weightFound(g.n, false);//true once a node's distance is complete

    //heuristic is the straight-line distance from u to the target t
    //it never overestimates the real distance so A* still finds the best option
    vector<double> h(g.n);
    for (int u = 0; u < g.n; u++) {
        h[u] = e_dist(g.points[u], g.points[t]);
    }

    // min-heap where the top is the most promising node
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> heap;

    smallestWeight[s] = 0.0;//d[s] = 0
    heap.push(make_pair(smallestWeight[s] + h[s], s));//f[s] = 0 + h[s]

    while (!heap.empty()) {
        int v = heap.top().second;// node with the smallest f
        heap.pop();

        if (weightFound[v]) continue;//already finished
        weightFound[v] = true;

        if (v == t) return smallestWeight[t];//stop when t is extracted

        // relax each neighbor like Dijkstra
        for (int i = 0; i < (int)g.adj[v].size(); i++) {
            int z = g.adj[v][i].to_nbr;
            double w = g.adj[v][i].weight;
            if (smallestWeight[v] + w < smallestWeight[z]) {
                smallestWeight[z] = smallestWeight[v] + w;// update if needed
                double f = smallestWeight[z] + h[z];// recompute if you update
                heap.push(make_pair(f, z));
            }
        }
    }
    return INF;//didnt find t 
}

//find the difference betweeen two clock readings
double elapsedMs(chrono::steady_clock::time_point start, chrono::steady_clock::time_point stop) {
    return chrono::duration<double, milli>(stop - start).count();
}

//function that gives the median of a list of times
double median(vector<double> times) {
    //sort them
    sort(times.begin(), times.end());
    int mid = times.size() / 2;
    //return the average of the two middle element if the size is evem
    if (times.size() % 2 == 0) {
        return (times[mid - 1] + times[mid]) / 2.0;
    }
    //return the middle element if its odd and theres a clear middle element
    return times[mid];
}


//test function for dijkstras algorithm that builds a graph from the given 
//points, picks s and t, and returns the shortest-path distance.
double Test_Me_Dijkstra(vector<Point>& points, int k = 10) {
    Graph g = buildGraph(points, k);
    pair<int, int> st = pickSourceTarget(points);
    return dijkstra(g, st.first, st.second);
}


//test Me function for A* that does the same thing as the last
double Test_Me_Astar(vector<Point>& points, int k = 10) {
    Graph g = buildGraph(points, k);
    pair<int, int> st = pickSourceTarget(points);
    return aStar(g, st.first, st.second);
}
int main(int argc, char const *argv[]) {
    //run the Test Me functions on exactly 50 points
    vector<Point> test = make_points(50, 7);
    cout << "Dijkstra Test: " << Test_Me_Dijkstra(test) << endl;
    cout << "A* Test: " << Test_Me_Astar(test) << endl;

    //open file
    ofstream outFile("results.txt");
    //sizes for n
    vector<int> sizes = {100, 500, 1000, 5000, 10000, 20000};
    //the number of neighbors k
    vector<int> neighbors = {5, 10, 20, 50};
    int trials = 1;//number of random graphs per (n, k) (I tried more than one to be more accurate with the times but it was taking too long)
    unsigned base_seed = 42;//change this to get different random points

    //header line so the python script knows the columns
    outFile << left << setw(8) << "n" << setw(6) << "k"
            << setw(16) << "dijkstra_ms" << setw(16) << "astar_ms"
            << setw(14) << "distance" << setw(12) << "unreachable" << endl;

    //overarching loop to go through all of the sizes
    for (size_t i = 0; i < sizes.size(); i++) {
        int n = sizes[i];
        for (size_t j = 0; j < neighbors.size(); j++) { //loop to go through every k
            int k = neighbors[j];
            vector<double> dijkstraTimes, astarTimes; //vectors for the times of each algorithm
            double distance = 0.0;   //shortest distance from the last trial
            int unreachable = 0;     //how many trials had no path from s to t

            for (int t = 0; t < trials; t++) { //for loop for each trial
                //build the points and graph BEFORE starting any timer
                vector<Point> pts = make_points(n, base_seed + t);
                Graph g = buildGraph(pts, k);
                pair<int, int> st = pickSourceTarget(pts);
                int s = st.first;
                int target = st.second;

                //warm up
                dijkstra(g, s, target);
                aStar(g, s, target);

                //time dijkstra
                chrono::steady_clock::time_point start = chrono::steady_clock::now();
                double d1 = dijkstra(g, s, target);
                chrono::steady_clock::time_point stop = chrono::steady_clock::now();
                double dTime = elapsedMs(start, stop);

                //time A*
                start = chrono::steady_clock::now();
                double d2 = aStar(g, s, target);
                stop = chrono::steady_clock::now();
                double aTime = elapsedMs(start, stop);

                //unreachable os we report it and do not count it in the runtime
                if (isinf(d1) || isinf(d2)) {
                    unreachable++;
                    cout << "n = " << n << " k = " << k << " trial " << t << ": t unreachable, distance = INF" << endl;
                    continue;
                }

                //check that both algorithms found the same shortest distance
                if (fabs(d1 - d2) > 1e-9) {
                    cout << "Mismatch at n = " << n << " k = " << k << ": " << d1 << " vs " << d2 << endl;
                }

                dijkstraTimes.push_back(dTime);
                astarTimes.push_back(aTime);
                distance = d1;
            }

            //print it out to a file for python to read so it can make the graphs
            outFile << left << setw(8) << n << setw(6) << k;
            if (dijkstraTimes.empty()) { //every trial was unreachable
                outFile << setw(16) << "INF" << setw(16) << "INF" << setw(14) << "INF";
            } else {
                outFile << setw(16) << median(dijkstraTimes)
                        << setw(16) << median(astarTimes)
                        << setw(14) << distance;
            }
            outFile << setw(12) << unreachable << endl;
        }
    }
    outFile.close();

    return 0;
}// main