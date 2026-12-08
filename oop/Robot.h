#ifndef ROBOT_H
#define ROBOT_H

#include <vector>

#include "Ability.h"
#include "Status.h"

class Robot {
 private:
  const int kDefaultHealAmount = 10;
  const int kRankUpHealthBonus = 10;
  const int kRankUpAttackBonus = 2;
  const int kRankUpEnergyBonus = 5;
  const int kRankUpThresholdBonus = 20;

  int health_;
  int max_health_;
  int attack_;
  int energy_;
  int max_energy_;
  int xp_;
  int xp_to_next_rank_;
  int rank_;
  bool is_enemy_;
  bool is_player_;
  int x_;
  int y_;
  int speed_;
  int visibility_;
  std::vector<Ability*> abilities_;
  bool just_leveled_up_ = false;
  std::vector<Status*> statuses_;
  int attack_boost_ = 0;

  void clamp_value(int& current, int amount, int max_value, bool is_decrease);
  void rank_up();
  template <typename Predicate>
  void filter_statuses(Predicate should_remove) {
    std::vector<Status*> active_statuses;
    for (Status* status : statuses_) {
      if (should_remove(status)) {
        delete status;
      } else {
        active_statuses.push_back(status);
      }
    }
    statuses_ = active_statuses;
  }

 public:
  Robot(int max_health, int attack, int max_energy, int xp_to_next_rank,
        bool is_enemy, bool is_player = false, int x = 0, int y = 0,
        int speed = 1, int visibility = 3);
  ~Robot();

  int get_health() const;
  int get_max_health() const;
  int get_attack() const;
  int get_energy() const;
  int get_max_energy() const;
  int get_xp() const;
  int get_rank() const;
  int get_xp_to_next_rank() const;
  bool is_enemy() const;
  bool is_player() const;
  int get_x() const;
  int get_y() const;
  int get_speed() const;
  int get_visibility() const;
  int get_attack_boost() const;

  void clear_all_statuses();

  Ability* get_ability() const;
  Ability* get_ability(int index) const;
  const std::vector<Ability*>& get_abilities() const;
  int get_ability_count() const;
  void add_ability(Ability* ability);
  bool has_ability(const std::string& name) const;

  void take_damage(int damage);
  void heal(int heal_amount);
  bool gain_xp(int amount_xp);
  void restore_energy(int amount_energy);
  void deduct_energy(int amount);
  void interact(Robot& other);
  void set_position(int x, int y);
  bool consume_level_up();

  void add_status(Status* status);
  bool has_status(const std::string& name) const;
  void tick_statuses();
  void clear_expired_statuses();
  void remove_status(const std::string& name);

  const std::vector<Status*>& get_statuses() const;
  int get_item_count() const;
  void item_use(int index);
  int get_current_attack() const;
  void apply_attack_boost(int bonus);
  void remove_attack_boost();
  void restore_state(int health, int energy, int xp, int xp_to_next, int rank,
                     int attack_boost);

  void scale_stats(double multiplier);
};

#endif