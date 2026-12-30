#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

class Graph {
public:
    using Vertex = std::size_t;

private:
    std::vector<std::vector<Vertex>> adj_;

public:
    explicit Graph(std::size_t n);

    void add_edge(Vertex from, Vertex to);
    const std::vector<Vertex>& neighbors(Vertex v) const;
    std::size_t vertex_count() const;
};

inline Graph::Graph(std::size_t n): adj_(n){}

inline void Graph::add_edge(Vertex from, Vertex to){
    if(from >= vertex_count() || to >= vertex_count())
        throw std::out_of_range("Invalid vertex.");

    if(from == to) return;
    for(std::size_t i = 0; i < adj_[from].size(); ++i){
        if(to == adj_[from][i]) return;
    }
    adj_[from].push_back(to);
}

inline const std::vector<Graph::Vertex>& Graph::neighbors(Vertex v) const{
    return adj_.at(v);
}

inline std::size_t Graph::vertex_count() const{
    return adj_.size();
}