#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <queue>

using namespace std;

class Graph {
private:
    unordered_map<string, unordered_set<string>> adj;

public:
    Graph() {}

    bool hasVertex( string& v)  {
        return adj.find(v) != adj.end();
    }

    bool addVertex( string& v) {
        if (hasVertex(v)) return false;
        adj[v] = unordered_set<string>();
        return true;
    }

    bool addEdge( string& a,  string& b) {
        if (!hasVertex(a) || !hasVertex(b) || a == b) return false;
        adj[a].insert(b);
        adj[b].insert(a);
        return true;
    }
    
     unordered_set<string>& neighborsSet( string& v)  {
        return adj.at(v);
    }

    vector<string> neighbors( string& v)  {
        vector<string> out;
        if (!hasVertex(v)) return out;
        for (auto& x : adj.at(v)) out.push_back(x);
        return out;
    }

    int shortestPathLength( string& a,  string& b)  {
        if (!hasVertex(a) || !hasVertex(b)) return -1;
        if (a == b) return 0;

        queue<string> q;
        unordered_map<string, int> dist;

        q.push(a);
        dist[a] = 0;

        while (!q.empty()) {
            string cur = q.front();
            q.pop();

            for (auto& nb : adj.at(cur)) {
                if (!dist.count(nb)) {
                    dist[nb] = dist[cur] + 1;
                    if (nb == b) return dist[nb];
                    q.push(nb);
                }
            }
        }
        return -1;
    }
};

#endif