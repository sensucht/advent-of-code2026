#include <fstream>
#include <iostream>
#include <string>
using namespace std;

int main() {
  string sequence = "roygbv";
  string reordered = "";
  string program;
  int current = 0;
  int total = 0;

  ifstream file("input.txt");
  file >> program;
  file.close();

  for (int j = 6; j >= 1; j--) {
    for (int i = 0; i < program.size(); i++) {
      int destination = sequence.find(program[i]);
      int distance = (destination - current + 6) % 6;

      if (distance == 0) {
        distance = 6;
      }

      if (distance == j) {
        reordered += program[i];
      }
    }
  }

  for (int i = 0; i < reordered.size(); i++) {
    int destination = sequence.find(reordered[i]);
    int distance = (destination - current + sequence.size()) % sequence.size();

    if (distance == 0) {
      distance = sequence.size();
    }

    total += distance;
    current = destination;
  }

  cout << total << endl;

  return 0;
}
