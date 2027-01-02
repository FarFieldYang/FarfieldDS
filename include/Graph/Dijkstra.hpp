#pragma once

#include "WeightedGraph.hpp"
#include "../MinHeap.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

class Dijkstra {
public:
    using Vertex = WeightedGraph::Vertex;
    using Distance = long long;

private:
    using Entry = std::pair<Distance, Vertex>;

    static constexpr Distance INF = std::numeric_limits<Distance>::max();

    Vertex source_;
    std::vector<Distance> dist_;
    std::vector<Vertex> edge_to_;

public:
    Dijkstra(const WeightedGraph& g, Vertex source);

    bool has_path_to(Vertex v) const;
    Distance dist_to(Vertex v) const;
    std::vector<Vertex> shortest_path_to(Vertex v) const;
};

inline Dijkstra::Dijkstra(const WeightedGraph& g, Vertex source)
    : source_(source),
      dist_(g.vertex_count(), INF),
      edge_to_(g.vertex_count(), g.vertex_count()){

    if(source >= g.vertex_count())
        throw std::out_of_range("Invalid source vertex.");

    for(Vertex v = 0; v < g.vertex_count(); ++v){
        for(const auto& edge : g.neighbors(v)){
            if(edge.weight < 0)
                throw std::invalid_argument("Negative edge weight.");
        }
    }

    MinHeap<Entry> fringe;

    dist_[source] = 0;
    edge_to_[source] = source;

    fringe.add({0, source});

    while(fringe.size() > 0){
        Entry smallest = fringe.remove_smallest();
        if(smallest.first > dist_[smallest.second]) continue;

        for(auto i : g.neighbors(smallest.second)){
            if(dist_[i.to] > smallest.first + i.weight){
                dist_[i.to] = smallest.first + i.weight;
                fringe.add({dist_[i.to], i.to});
                edge_to_[i.to] = smallest.second;
            }
        }
    }   
}

inline bool Dijkstra::has_path_to(Vertex v) const{
    return dist_.at(v) != INF;
}

inline Dijkstra::Distance Dijkstra::dist_to(Vertex v) const{
    if(!has_path_to(v))
        throw std::invalid_argument("No path.");
    return dist_.at(v);
}

inline std::vector<Dijkstra::Vertex> Dijkstra::shortest_path_to(Vertex v) const{
    if(!has_path_to(v))
        throw std::invalid_argument("No path.");
    std::vector<Vertex> result{};
    Vertex tmp = v;
    while(tmp != source_){
        result.push_back(tmp);
        tmp = edge_to_.at(tmp);
    }
    result.push_back(source_);
    std::reverse(result.begin(), result.end());
    return result;
}