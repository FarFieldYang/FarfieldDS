#pragma once

#include "Graph.hpp"
#include "../ArrayDeque.hpp"

#include <stdexcept>
#include <vector>

class BFS {
public:
    using Vertex = Graph::Vertex;

private:
    std::vector<int> dist_;
    std::vector<Vertex> order_;
    

public:
    BFS(const Graph& g, Vertex start);

    bool reachable(Vertex v) const;
    int dist_to(Vertex v) const;
    const std::vector<Vertex>& order() const;
};

inline BFS::BFS(const Graph& g, Vertex start): dist_(g.vertex_count(), -1){
    if(start >= g.vertex_count())
        throw std::out_of_range("Invalid start vertex.");

    ArrayDeque<Vertex> queue;
    queue.push_back(start);

    dist_[start] = 0;

    while(queue.size() != 0){
        Vertex front = queue.pop_front();
        order_.push_back(front);

        for(Vertex neighbor : g.neighbors(front)){
            if(dist_[neighbor] == -1){
                queue.push_back(neighbor);
                dist_[neighbor] = dist_[front] + 1;
            } 
        }
    }
}

inline bool BFS::reachable(Vertex v) const{
    return dist_.at(v) != -1;
}

inline int BFS::dist_to(Vertex v) const{
    return dist_.at(v);
}

inline const std::vector<BFS::Vertex>& BFS::order() const{
    return order_;
}