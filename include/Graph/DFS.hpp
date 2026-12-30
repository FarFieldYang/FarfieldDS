#pragma once

#include "Graph.hpp"

#include <stdexcept>
#include <vector>

class DFS {
public:
    using Vertex = Graph::Vertex;

private:
    std::vector<bool> marked_;
    std::vector<Vertex> pre_order_;
    std::vector<Vertex> post_order_;

    void dfs(const Graph& g, Vertex v);

public:
    DFS(const Graph& g, Vertex start);

    bool reachable(Vertex v) const;
    const std::vector<Vertex>& pre_order() const;
    const std::vector<Vertex>& post_order() const;
};

inline DFS::DFS(const Graph& g, Vertex start): marked_(g.vertex_count(), false){
    if(start >= g.vertex_count())
        throw std::out_of_range("Invalid start vertex.");
    dfs(g, start);
}

inline void DFS::dfs(const Graph& g, Vertex v){
    if(marked_[v]) return;

    marked_[v] = true;

    pre_order_.push_back(v);

    for(Vertex i : g.neighbors(v)){
        dfs(g, i);
    }
    
    post_order_.push_back(v);
}

inline bool DFS::reachable(Vertex v) const{
    return marked_.at(v);
}

inline const std::vector<DFS::Vertex>& DFS::pre_order() const{
    return pre_order_;
}

inline const std::vector<DFS::Vertex>& DFS::post_order() const{
    return post_order_;
}