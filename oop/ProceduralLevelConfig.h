#ifndef PROCEDURAL_LEVEL_CONFIG_H
#define PROCEDURAL_LEVEL_CONFIG_H

struct ProceduralLevelConfig {
  int width;
  int height;
  int wall_divisor;
  int difficult_divisor;
  int enemy_count;
  int enemy_rank;
  int enemy_hp;
  int enemy_attack;
  int enemy_energy;
  int enemy_xp;
  int heal_chance_percent;
  int ally_count;
  int ally_hp;
  int ally_attack;
  int factory_count;
  int factory_cooldown;
  int level_number;
};

#endif
