#include <bits/stdc++.h>
#include <iostream>
#include <fstream>
#include <stack>
#include <string>
#include <vector>
#include <sstream>
using namespace std;
/**
 * @file alg_projekt_tp.cpp
 * @brief Dokumentácia k projektu ALG_2 – Primov algoritmus.
 */

struct Edge
{
    std::pair<int, int> u;
    std::pair<int, int> v;
    int cost;
};

/**
 * @brief Načítanie hrán z textového súboru, kde každá řádka obsahuje dvě čísla reprezentující hranu mezi dvěma vrcholy.
 * @param filename 
 * @return std::vector<Edge> 
 */
std::vector<Edge> read_lines(const std::string& filename, int &rows, int &cols, int &northCol, int &southCol) {
    std::ifstream file(filename);
    file >> rows ;
    file >> cols; // načítanie velkosti grafu
    // nacitanie polohy severnej a juznej stoly
    file >> northCol;
    file >> southCol;
    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::vector<Edge> edges;
    int r1, c1, r2, c2, cost;
    string line;

    while (getline(file, line))
    {
        sscanf(
            line.c_str(),
            "(%d,%d) (%d,%d) %d",
            &r1, &c1,
            &r2, &c2,
            &cost);

        edges.push_back({{r1,c1},{r2,c2},cost});
    }

    return edges;
}

void print_edges(const std::vector<Edge>& edges) {
    for (const auto& edge : edges) {
        std::cout <<"(" << edge.u.first << "," << edge.u.second << ") " << "(" << edge.v.first << "," << edge.v.second << ") " << edge.cost << "\n";
    }
}

// Returns total weight of the Minimum Spanning Tree
void primMST(std::vector<vector<pair<int, int>>> &adj, int northCol, int southCol) {
    int V = adj.size();
    vector<int> path(V, -1); // Stores constructed MST
    // Min-heap storing {weight, vertex}
    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;

    // Marks vertices already taken in MST
    vector<bool> visited(V, false);

    int res = 0;
    int walls_broken = 0;
    // Start from weight 0
    int start_vertex = northCol; // Starting from the north column
    pq.push({0, start_vertex});
    std::vector<Edge> mst_edges; // To store the edges in the MST

    while (!pq.empty()) {

        auto p = pq.top();
        pq.pop();

        int wt = p.first;
        int u = p.second;

        if (visited[u])
            continue;

        res += wt;
        visited[u] = true;
        walls_broken++;
        mst_edges.push_back({{path[u] / (adj.size() - 2), path[u] % (adj.size() - 2)}, {u / (adj.size() - 2), u % (adj.size() - 2)}, wt});
        // Push adjacent edges
        for (auto &v : adj[u]) {

            if (!visited[v.first]) {
                pq.push({v.second, v.first});
            }
        }
    }
    cout << "Number of walls to break: " << walls_broken << endl;
    cout << "Overall complexity of the construction project: " << res << endl;
    cout << "Edges in the Minimum Spanning Tree:" << endl;
    print_edges(mst_edges);
}

/**
 * @brief Vytvorenie zoznamu susedov zo zoznamu hrán. Táto funkcia najprv zistí maximálny vrchol 
 * v zozname hrán, aby vedela, koľko vrcholov má graf. Potom vytvorí prázdny zoznam susedov pre 
 * každý vrchol a naplní ho na základe hrán. Každá hrana pridá suseda do zoznamu susedov pre oba 
 * vrcholy, ktoré spája.
 * 
 * @param edges 
 * @return std::vector<std::vector<int>> 
 */
vector<vector<pair<int,int>>> make_adj_list(
    const vector<Edge>& edges,
    int rows,
    int cols,
    int northCol,
    int southCol)
{
    int NORTH = rows * cols;
    int SOUTH = rows * cols + 1;
    vector<vector<pair<int,int>>> adj(rows * cols+2); // +2 for NORTH and SOUTH

    for (const auto& e : edges)
    {
        int u = e.u.first * cols + e.u.second;
        int v = e.v.first * cols + e.v.second;

        adj[u].push_back({v, e.cost});
        adj[v].push_back({u, e.cost});
    }
    int south_cell = (rows - 1) * cols + southCol;
    int north_cell = 0 * cols + northCol;
    adj[NORTH].push_back({north_cell, 0});
    adj[north_cell].push_back({NORTH, 0});
    adj[SOUTH].push_back({south_cell, 0});
    adj[south_cell].push_back({SOUTH, 0});

    return adj;
}


void print_adj_list(const vector<vector<pair<int,int>>>& adj) {
    for (size_t i = 0; i < adj.size(); i++) {
        cout << i << ": ";
        for (const auto& to : adj[i]) {
            cout << "(" << to.first << ", " << to.second << ") ";
        }
        cout << "\n";
    }
}

/**
 * @brief Hlavná funkcia programu. Táto funkcia načíta hrany z textového súboru, vytvorí zoznam susedov, vypíše zoznam hrán a zoznam susedov, spočíta počet komponentov, nájde mosty, navrhne odstránenie niektorých hrán a pridanie nových hrán medzi komponentami, a nakoniec vypíše počet komponentov po navrhovanej oprave.
 */

int main(int argc, char *argv[]) {
    int n, m;
    int northCol, southCol;
    std::vector<Edge> edges;
    if (argc != 2) {
        std::cerr << "Pouzitie: " << argv[0] << " <nazov_suboru>\n";
        return 1;
    }
    std::string filename = argv[1];
    if (!std::ifstream(filename)) {
        std::cerr << "Subor " << filename << " neexistuje.\n";
        return 1;
    }
    
    edges = read_lines(filename, n, m, northCol, southCol); // načítanie hrán
    cout << "Nazov suboru: " << filename << endl;
    cout << "Horizontalny rozmer: " << n << endl;
    cout << "Vertikalny rozmer: " << m << endl;
    cout << "Pocet vrcholov: " << n * m << endl;
    cout << "Severna stola: " << northCol << endl;
    cout << "Juzna stola: " << southCol << endl;

    // print_edges(edges);
    auto adj = make_adj_list(edges, n, m, northCol, southCol); // vytvorenie zoznamu susedov
    // primMST(adj); // výpočet minimálneho kostrového stromu
    print_adj_list(adj); // výpis zoznamu susedov
    primMST(adj, northCol, southCol);
    return 0;
}