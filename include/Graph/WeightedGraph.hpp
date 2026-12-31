#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

class WeightedGraph {
public:
    using Vertex = std::size_t;
    struct Edge{
        Vertex to;
        int weight;
    };

private:
    std::vector<std::vector<Edge>> adj_;

public:
    explicit WeightedGraph(std::size_t n);

    void add_edge(Vertex from, Vertex to, int weight);
    const std::vector<Edge>& neighbors(Vertex v) const;
    std::size_t vertex_count() const;
};

inline WeightedGraph::WeightedGraph(std::size_t n): adj_(n){}

inline void WeightedGraph::add_edge(Vertex from, Vertex to, int weight){
    if(from >= vertex_count() || to >= vertex_count())
        throw std::out_of_range("Invalid vertex.");

    if(from == to) return;
    for(std::size_t i = 0; i < adj_[from].size(); ++i){
        if(to == adj_[from][i].to) return;
    }
    adj_[from].push_back({to, weight});
    adj_[to].push_back({from, weight});
}

inline const std::vector<WeightedGraph::Edge>& WeightedGraph::neighbors(Vertex v) const{
    return adj_.at(v);
}

inline std::size_t WeightedGraph::vertex_count() const{
    return adj_.size();
}