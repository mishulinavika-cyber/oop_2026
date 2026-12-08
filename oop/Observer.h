#ifndef OBSERVER_H
#define OBSERVER_H

template <typename T>
class Game;

template <typename T>
class Observer {
 public:
  virtual ~Observer() = default;
  virtual void update(const Game<T>& game) = 0;
};

#endif