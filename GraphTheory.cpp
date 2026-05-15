#include <iostream>
#include <map>
#include <vector>
#include <set>
#include <algorithm>


class Graph {
private:
    std::map<char, std::vector<char>> nodes;

public:
    void addNode(char node) {
        if (nodes.find(node) == nodes.end()) {
            nodes[node] = std::vector<char>();
        }
    }

    void addEdge(char node_1, char node_2) {
        // Ajouter les nodes s'ils n'existent pas
        addNode(node_1);
        addNode(node_2);

        // Ajouter l'arête dans les deux sens (Graph non orienté)
        if (std::find(nodes[node_1].begin(), nodes[node_1].end(), node_2) == nodes[node_1].end()) {
            nodes[node_1].push_back(node_2);
        }
        if (std::find(nodes[node_2].begin(), nodes[node_2].end(), node_1) == nodes[node_2].end()) {
            nodes[node_2].push_back(node_1);
        }
    }

    struct Resultat {
        int nodes;
        int edges;
        int total;
    };

    Resultat counterElements() {
        int numberNodes = nodes.size();

        // Compter les arêtes uniques
        std::set<std::pair<char, char>> edges_seen;

        for (const auto& paire : nodes) {
            char node = paire.first;
            for (char сосед : paire.second) {
                // Éviter de compter deux fois la même arête
                auto node_1 = std::make_pair(node, сосед);
                auto node_2 = std::make_pair(сосед, node);

                if (edges_seen.find(node_1) == edges_seen.end() && 
                    edges_seen.find(node_2) == edges_seen.end()) {
                    edges_seen.insert(node_1);
                }
            }
        }

        int numberEdges = edges_seen.size();
        
        Resultat res;
        res.nodes = numberNodes;
        res.edges = numberEdges;
        res.total = numberNodes + numberEdges;
        
        return res;
    }

    void showGraph() {
        std::cout << "Graph structure (nodes - edges):" << std::endl;
        for (const auto& paire : nodes) {
            std::cout << "  " << paire.first << " -> ";
            for (size_t i = 0; i < paire.second.size(); ++i) {
                if (i > 0) std::cout << ", ";
                std::cout << paire.second[i];
            }
            std::cout << std::endl;
        }
    }
};

int main() {
    // Créer un nouveau Graph
    Graph Graph;

    // Ajouter des arêtes (edges) pour créer des liaisons
    std::vector<std::pair<char, char>> connexions = {
        {'A', 'B'}, {'A', 'C'}, {'B', 'D'},
        {'C', 'E'}, {'D', 'F'}, {'E', 'G'},
        {'F', 'H'}, {'A', 'F'}, {'G', 'A'},
        {'F', 'C'}
    };

    for (const auto& conn : connexions) {
        Graph.addEdge(conn.first, conn.second);
    }

    // Ajouter tous les nodes de A à Z
    for (char c = 'A'; c <= 'I'; ++c) {
        Graph.addNode(c);
    }

    // Afficher le Graph
    Graph.showGraph();

    // Compter les éléments
    auto resultat = Graph.counterElements();
    std::cout << "\nCount result:\n" << std::endl;

    std::cout << "Number of nodes (connection points): " << resultat.nodes << std::endl;
    std::cout << "Number of edges: " << resultat.edges << std::endl;
    std::cout << "Total number of elements: " << resultat.total << std::endl;

    return 0;
}