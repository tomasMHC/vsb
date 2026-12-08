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

struct MSTEdge
{
    int parent;
    int vertex;
    int cost;
};

vector<MSTEdge> mst;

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

    while (getline(file, line)) {
        sscanf(line.c_str(), "(%d,%d) (%d,%d) %d", &r1, &c1, &r2, &c2, &cost);
        edges.push_back({{r1,c1},{r2,c2},cost});
    }
    return edges;
}

void print_edges(const std::vector<Edge>& edges) {
    for (const auto& edge : edges) {
        std::cout <<"(" << edge.u.first << "," << edge.u.second << ") " << "(" << edge.v.first << "," << edge.v.second << ") " << edge.cost << "\n";
    }
}
string vertexToString(int v, int rows, int cols) {
    int r = v / cols;
    int c = v % cols;
    return "(" + to_string(r) + "," + to_string(c) + ")";
}

/**
 * @brief Funkcia primMST implementuje Primov algoritmus na výpočet minimálneho kostrového stromu (MST) pre daný graf reprezentovaný zoznamom susedov. Algoritmus začína od severného vrcholu a postupne pridáva najlacnejšie hrany, ktoré spájajú navštívené vrcholy s nenavštívenými vrcholmi, až kým nie sú všetky vrcholy zahrnuté v MST. Funkcia vracia zoznam hrán, ktoré tvoria minimálny kostrový strom, a zároveň vypisuje počet prekonaných stien a celkovú cenu.
 * @param adj Zoznam susedov reprezentujúci graf, kde každý vrchol má zoznam párov (susedný vrchol, cena hrany).
 * @param rows Počet riadkov v mriežke grafu.
 * @param cols Počet stĺpcov v mriežke grafu.
 * @param northCol Index severného vrcholu, od ktorého sa začína výpočet MST.
 * @param southCol Index južného vrcholu, ktorý je cieľom výpočtu MST.
 * @return vector<MSTEdge> Zoznam hrán, ktoré tvoria minimálny kostrový strom, kde každá hrana obsahuje rodičovský vrchol, cieľový vrchol a cenu hrany.
 */
vector<MSTEdge> primMST(const vector<vector<pair<int,int>>>& adj, int rows, int cols, int northCol, int southCol) {
    int V = adj.size(); // number of vertices

    vector<bool> visited(V, false);
    vector<int> parent(V, -1);
    vector<int> key(V, INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    int startVertex = northCol; // start from the north 
    pq.push({0, startVertex}); // start from vertex 0
    key[startVertex] = 0;
    while (!pq.empty()) {
        auto [cost, u] = pq.top();
        pq.pop();
        if (visited[u])
            continue;
        visited[u] = true;
        for (auto [v, edgeCost] : adj[u]) {
            if (!visited[v] && edgeCost < key[v]) {
                key[v] = edgeCost;
                parent[v] = u;
                pq.push({edgeCost, v});
            }
        }
    }

    int totalCost = 0;
    vector<MSTEdge> mstEdges;
    for (int v = 0; v < V; v++) {
        if (parent[v] == -1)
            continue;
        totalCost += key[v];
        mstEdges.push_back({parent[v], v, key[v]});
    }
    cout << "\nNumber of walls broken through: " << mstEdges.size() << endl;
    cout << "Total cost: " << totalCost << endl;
    return mstEdges;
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
vector<vector<pair<int,int>>> make_adj_list(const vector<Edge>& edges, int rows, int cols)
{
    vector<vector<pair<int,int>>> adj(rows * cols); 

    for (const auto& e : edges)
    {
        int u = e.u.first * cols + e.u.second;
        int v = e.v.first * cols + e.v.second;

        adj[u].push_back({v, e.cost});
        adj[v].push_back({u, e.cost});
    }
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

void print_mst_edges(const vector<MSTEdge>& mstEdges, int rows, int cols) {
    vector<MSTEdge> sortedMstEdges = mstEdges;
    sort(sortedMstEdges.begin(), sortedMstEdges.end(), [](const MSTEdge& a, const MSTEdge& b) {
        return a.cost < b.cost;});
    cout << "\n===== MST Edges =====\n";
    for (const auto& edge : sortedMstEdges) {
        cout << vertexToString(edge.parent, rows, cols) << "  " << vertexToString(edge.vertex, rows, cols) << "  " << edge.cost << "\n";
    }
}

void make_svg(const vector<vector<pair<int,int>>>& adj, const vector<MSTEdge>& mstEdges, int rows, int cols, int N, int S,const string& filename) {
    ofstream svgFile(filename);
    if (!svgFile.is_open()) {
        cerr << "Nepodarilo sa otvorit subor " << filename << " na zapis.\n";
        return;
    }

    svgFile << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << cols * 50 << "\" height=\"" << rows * 50 << "\">\n";
    svgFile << "<rect width=\"100%\" height=\"100%\" fill=\"white\"/>\n";       

    // Draw edges
    for (const auto& edge : mstEdges) {
        int x1 = (edge.parent % cols) * 50 + 25;
        int y1 = (edge.parent / cols) * 50 + 25;
        int x2 = (edge.vertex % cols) * 50 + 25;
        int y2 = (edge.vertex / cols) * 50 + 25;
        svgFile << "<line x1=\"" << x1 << "\" y1=\"" << y1 << "\" x2=\"" << x2 << "\" y2=\"" << y2 
                << "\" stroke=\"black\" stroke-width=\"2\" />\n";
    }

    // Draw vertices
    for (int i = 0; i < rows * cols; ++i) {
        int x = (i % cols) * 50 + 25;
        int y = (i / cols) * 50 + 25;
        svgFile << "<circle cx=\"" << x << "\" cy=\"" << y 
                << "\" r=\"10\" fill=\"grey\" />\n";
    }
    svgFile << "<circle cx=\"" << (N % cols) * 50 + 25 << "\" cy=\"" << 25 
            << "\" r=\"10\" fill=\"blue\" />\n";

    svgFile << "<circle cx=\"" << (S % cols) * 50 + 25 << "\" cy=\"" << ((rows-1) * 50 + 25) 
            << "\" r=\"10\" fill=\"red\" />\n";
   
    svgFile << "</svg>\n";
    svgFile.close();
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
    auto adj = make_adj_list(edges, n, m); // vytvorenie zoznamu susedov
    // primMST(adj); // výpočet minimálneho kostrového stromu
    print_adj_list(adj); // výpis zoznamu susedov
    auto mstEdges = primMST(adj, n, m, northCol, southCol); // výpočet minimálneho kostrového stromu
    print_mst_edges(mstEdges, n, m); // výpis hrán minimálneho kostrového stromu
    make_svg(adj, mstEdges, n, m, northCol, southCol, "mst.svg"); // vytvorenie SVG obrazu
    return 0;
}