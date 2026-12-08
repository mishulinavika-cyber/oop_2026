#include "Robot.h"

#include <algorithm>
#include <stdexcept>

#include "Ability.h"
#include "Shield.h"


Robot::Robot(int max_health, int attack, int max_energy, int xp_to_next_rank,
             bool is_enemy, bool is_player, int x, int y, int speed,
             int visibility) {
  if (max_health <= 0 || max_energy <= 0 || xp_to_next_rank <= 0 ||
      attack < 0 || x < 0 || y < 0 || speed < 1 || visibility < 1) {
    throw std::invalid_argument("Invalid initial robot parameters");
  }

  max_health_ = max_health;
  health_ = max_health;
  attack_ = attack;
  max_energy_ = max_energy;
  energy_ = max_energy;
  xp_ = 0;
  xp_to_next_rank_ = xp_to_next_rank;
  rank_ = 1;
  is_enemy_ = is_enemy;
  is_player_ = is_player;
  x_ = x;
  y_ = y;
  speed_ = speed;
  visibility_ = visibility;
}

Robot::~Robot() {
  for (Ability* ability : abilities_) {
    delete ability;
  }
  abilities_.clear();

  for (Status* status : statuses_) {
    delete status;
  }
  statuses_.clear();
}

int Robot::get_health() const { return health_; }
int Robot::get_max_health() const { return max_health_; }
int Robot::get_attack() const { return attack_; }
int Robot::get_energy() const { return energy_; }
int Robot::get_max_energy() const { return max_energy_; }
int Robot::get_xp() const { return xp_; }
int Robot::get_rank() const { return rank_; }
int Robot::get_xp_to_next_rank() const { return xp_to_next_rank_; }
bool Robot::is_enemy() const { return is_enemy_; }
int Robot::get_x() const { return x_; }
int Robot::get_y() const { return y_; }
int Robot::get_speed() const { return speed_; }
int Robot::get_visibility() const { return visibility_; }
bool Robot::is_player() const { return is_player_; }
Ability* Robot::get_ability() const {
  return abilities_.empty() ? nullptr : abilities_[0];
}
const std::vector<Ability*>& Robot::get_abilities() const { return abilities_; }
Ability* Robot::get_ability(int index) const {
  if (index >= 0 && index < static_cast<int>(abilities_.size())) {
    return abilities_[index];
  }
  return nullptr;
}
int Robot::get_ability_count() const { return abilities_.size(); }

int Robot::get_attack_boost() const { return attack_boost_; }

void Robot::clamp_value(int& current, int amount, int max_value,
                        bool is_decrease) {
  if (amount < 0) {
    throw std::invalid_argument("Amount can't be negative");
  }
  if (is_decrease) {
    current -= amount;
    if (current < 0) current = 0;
  } else {
    current += amount;
    if (current > max_value) current = max_value;
  }
}
void Robot::take_damage(int damage) {
  if (damage < 0) {
    throw std::invalid_argument("Damage can't be negative");
  }

  int actual_damage = damage;

  for (size_t i = 0; i < statuses_.size() && actual_damage > 0; ++i) {
    actual_damage = statuses_[i]->on_take_damage(*this, actual_damage);
  }

  if (actual_damage > 0) {
    clamp_value(health_, actual_damage, max_health_, true);
  }
}

void Robot::heal(int heal_amount) {
  clamp_value(health_, heal_amount, max_health_, false);
}

void Robot::restore_energy(int amount_energy) {
  clamp_value(energy_, amount_energy, max_energy_, false);
}

void Robot::deduct_energy(int amount) {
  clamp_value(energy_, amount, max_energy_, true);
}

void Robot::interact(Robot& other) {
  if (is_enemy_ != other.is_enemy_) {
    other.take_damage(attack_);
    this->take_damage(other.get_current_attack());
  } else {
    other.heal(kDefaultHealAmount);
    this->heal(kDefaultHealAmount);
  }
}

void Robot::rank_up() {
  rank_++;
  max_health_ += kRankUpHealthBonus;
  health_ = max_health_;
  attack_ += kRankUpAttackBonus;
  max_energy_ += kRankUpEnergyBonus;
  energy_ = max_energy_;
  xp_to_next_rank_ += kRankUpThresholdBonus;
  xp_ = 0;
  just_leveled_up_ = true;
}
bool Robot::gain_xp(int amount_xp) {
  if (amount_xp < 0) {
    throw std::invalid_argument("XP amount can't be negative");
  }
  xp_ += amount_xp;
  bool leveled_up = false;
  if (xp_ >= xp_to_next_rank_) {
    rank_up();
    leveled_up = true;
  }
  return leveled_up;
}
void Robot::set_position(int x, int y) {
  if (x < 0 || y < 0) {
    throw std::invalid_argument("Coordinates can't be negative");
  }
  x_ = x;
  y_ = y;
}

void Robot::add_ability(Ability* ability) {
  if (ability != nullptr) {
    abilities_.push_back(ability);
  }
}

bool Robot::consume_level_up() {
  if (just_leveled_up_) {
    just_leveled_up_ = false;
    return true;
  }
  return false;
}

bool Robot::has_ability(const std::string& name) const {
  for (const Ability* ability : abilities_) {
    if (ability->get_name() == name) return true;
  }
  return false;
}

void Robot::add_status(Status* status) {
  if (status == nullptr) return;

  for (Status* existing : statuses_) {
    if (existing->get_name() == status->get_name()) {
      existing->apply(*this);
      delete status;
      return;
    }
  }

  statuses_.push_back(status);
}

bool Robot::has_status(const std::string& name) const {
  for (const Status* status : statuses_) {
    if (status->get_name() == name) return true;
  }
  return false;
}

void Robot::tick_statuses() {
  for (Status* status : statuses_) {
    status->tick(*this);
  }
  clear_expired_statuses();
}

void Robot::clear_expired_statuses() {
  filter_statuses([](const Status* s) { return s->is_expired(); });
}

const std::vector<Status*>& Robot::get_statuses() const { return statuses_; }

int Robot::get_item_count() const {
  int count = 0;
  for (const Status* s : statuses_) {
    if (s->is_item()) count++;
  }
  return count;
}

void Robot::remove_status(const std::string& name) {
  filter_statuses([&name](const Status* s) { return s->get_name() == name; });
}

void Robot::item_use(int index) {
  if (index >= 0 && index < static_cast<int>(statuses_.size())) {
    Status* s = statuses_[index];
    if (s->is_item()) {
      s->use_item(*this);
      delete s;
      statuses_.erase(statuses_.begin() + index);
    }
  }
}

int Robot::get_current_attack() const { return attack_ + attack_boost_; }
void Robot::apply_attack_boost(int bonus) { attack_boost_ += bonus; }
void Robot::remove_attack_boost() { attack_boost_ = 0; }

void Robot::clear_all_statuses() {
  for (Status* status : statuses_) {
    delete status;
  }
  statuses_.clear();
  attack_boost_ = 0;
}

void Robot::restore_state(int health, int energy, int xp, int xp_to_next,
                          int rank, int attack_boost) {
  if (health <= 0 || health > max_health_ || energy < 0 ||
      energy > max_energy_ || xp < 0 || xp_to_next <= 0 || rank < 1 ||
      attack_boost < 0) {
    throw std::invalid_argument("Invalid saved robot state");
  }
  health_ = health;
  energy_ = energy;
  xp_ = xp;
  xp_to_next_rank_ = xp_to_next;
  rank_ = rank;
  attack_boost_ = attack_boost;
}

void Robot::scale_stats(double multiplier) {
  if (multiplier > 0.0) {
    max_health_ = std::max(1, static_cast<int>(max_health_ * multiplier));
    health_ = max_health_;
    attack_ = std::max(1, static_cast<int>(attack_ * multiplier));
    max_energy_ = std::max(1, static_cast<int>(max_energy_ * multiplier));
    energy_ = max_energy_;
  }
}
