#pragma once

struct Edge {
  int neighborID;
  int weight;
  bool closed = false;
  // Edge(int toID, int w, bool isClosed) : neighborID(toID), weight(w), closed(isClosed) {}
};