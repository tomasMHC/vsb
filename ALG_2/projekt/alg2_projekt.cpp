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
std::vector<Edge> read_lines(const std::string& filename) {
    std::ifstream file(filename);
    int n, m;
    int s, j;
    file >> n ;
    file >> m; // načítanie velkosti grafu
    // nacitanie polohy severnej a juznej stoly
    file >> s;
    file >> j;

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
int primMST(std::vector<vector<int>> &adj) {
    int V = adj.size();

    // Min-heap storing {weight, vertex}
    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;

    // Marks vertices already taken in MST
    vector<bool> visited(V, false);

    int res = 0;

    // Start from node 0
    pq.push({0, 0});

    while (!pq.empty()) {

        auto p = pq.top();
        pq.pop();

        int wt = p.first;
        int u = p.second;

        if (visited[u])
            continue;

        res += wt;
        visited[u] = true;

        // Push adjacent edges
        for (auto &v : adj[u]) {

            if (!visited[v]) {
                pq.push({1, v}); // Assuming weight of each edge is 1
            }
        }
    }

    return res;
}


/**
 * @brief Rekurzívna funkcia pre prechod grafu metodou DFS (Depth-First Search). Táto funkcia navštívi všetky vrcholy, ktoré sú dosiahnuteľné z daného vrcholu `s`, a pridá ich do výsledného zoznamu `res`.
 * 
 * @param adj 
 * @param visited 
 * @param s 
 * @param res 
 */
void dfsRec(vector<vector<int>> &adj, vector<bool> &visited, int s, vector<int> &res) {
    visited[s] = true;
    res.push_back(s);

    // Recursively visit all adjacent vertices that are not visited yet
    for (int i : adj[s])
        if (visited[i] == false)
            dfsRec(adj, visited, i, res);
}

/**
 * @brief Prechod grafu metodou DFS (Depth-First Search). Táto funkcia prejde všetky vrcholy grafu a v prípade, že narazí na neobídaný vrchol, spustí rekurzívnu funkciu `dfsRec` na tento vrchol. Výsledkom je zoznam všetkých vrcholov v poradí, v akom boli navštívené.
 * 
 * @param adj 
 * @return vector<int> 
 */
vector<int> dfs(vector<vector<int>> &adj) {
    vector<bool> visited(adj.size(), false);
    vector<int> res;

    // Loop through all vertices 
    // to handle disconnected graph
    for (int i = 0; i < adj.size(); i++) {
        if (visited[i] == false) {
            dfsRec(adj, visited, i, res);
        }
    }
    return res;
}

/**
 * @brief Rekurzívna funkcia pre hľadanie komponentov grafu metodou DFS (Depth-First Search). Táto funkcia navštívi všetky vrcholy, ktoré sú dosiahnuteľné z daného vrcholu `v`, a priradí im číslo komponentu `c` v zozname `comp`.
 * 
 * @param v 
 * @param c 
 * @param adj 
 * @param comp 
 */
void dfs_comp(int v, int c, vector<vector<int>> &adj, vector<int> &comp) {
    comp[v] = c;
    for (int to : adj[v]) {
        if (comp[to] == -1)
            dfs_comp(to, c, adj, comp);
    }
}

/**
 * @brief Vytvorenie zoznamu susedov zo zoznamu hrán. Táto funkcia najprv zistí maximálny vrchol v zozname hrán, aby vedela, koľko vrcholov má graf. Potom vytvorí prázdny zoznam susedov pre každý vrchol a naplní ho na základe hrán. Každá hrana pridá suseda do zoznamu susedov pre oba vrcholy, ktoré spája.
 * 
 * @param edges 
 * @return std::vector<std::vector<int>> 
 */
std::vector<vector<int>> make_adj_list(std::vector<Edge> &edges) {
    int maxv = 0;
    // najprv musime zistit kolko vrcholov mame
    for (auto &e : edges) {
        maxv = max(maxv, max(e.u.first, e.v.first));
    }
    std::vector<vector<int>> adj(maxv + 1);
    for (auto &e : edges) {
        adj[e.u.first].push_back(e.v.first);
        adj[e.v.first].push_back(e.u.first);
    }
    return adj;
}

/**
 * @brief Spočítanie počtu komponentov grafu. Táto funkcia prejde všetky vrcholy grafu a v prípade, že narazí na neobídaný vrchol, spustí rekurzívnu funkciu `dfsRec` na tento vrchol, aby označila všetky vrcholy v tej istej komponente ako navštívené. Počet komponentov sa zvyšuje o 1 vždy, keď sa nájde nový nenavštívený vrchol.
 * 
 * @param adj 
 * @return int 
 */
int components_count(vector<vector<int>> &adj) {
    vector<bool> visited(adj.size(), false);
    int components = 0;
    std::vector<int> res;
    for (int i = 0; i < adj.size(); i++) {
        if (!visited[i]) {
            components++;          // new component found
            dfsRec(adj, visited, i, res); // mark all vertices in this component as visited
        }
    }
    return components;
}


/**
 * @brief Hlavná funkcia programu. Táto funkcia načíta hrany z textového súboru, vytvorí zoznam susedov, vypíše zoznam hrán a zoznam susedov, spočíta počet komponentov, nájde mosty, navrhne odstránenie niektorých hrán a pridanie nových hrán medzi komponentami, a nakoniec vypíše počet komponentov po navrhovanej oprave.
 */

int main(int argc, char *argv[]) {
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
    edges = read_lines(filename); // načítanie hrán
    cout << "Nazov suboru: " << filename << endl;

    print_edges(edges);
    // primMST(make_adj_list(edges));
    return 0;
}