//
// Created by mkuprowski on 07.09.22.
//
#include <stdint.h>
#include <set>
#include <cmath>
#include <numeric>
#include "data_structs.hpp"

namespace nct::ml::motion_anomaly{

static double get_euclidean_distance(const Observation& data_point,const SingleCluster& cluster){
  return std::sqrt(std::pow(cluster.cluster_center_.direction_ - data_point.direction_,2.0) +
      std::pow(cluster.cluster_center_.velocity_ - data_point.velocity_,2.0) +
      std::pow(cluster.cluster_center_.size_ - data_point.size_,2.0));
}

static double get_cumulative_distance_to_n_nearest_clusters(const Observation& data_point, uint8_t num_of_nearest_clusters){
  std::set<double> lowest_distances;

  for(const auto& cluster : good_clusters_set){
    auto dist = get_euclidean_distance(data_point,cluster);
    if(lowest_distances.size() >= num_of_nearest_clusters){
      if(dist < *(lowest_distances.end()--)){
        lowest_distances.erase(lowest_distances.end()--);
        lowest_distances.insert(dist);
      }
    }
    else{
      lowest_distances.insert(dist);
    }
  }

  return std::accumulate(lowest_distances.cbegin(),lowest_distances.cend(),0.0);
}

};