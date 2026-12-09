# Fight Or Flight

<p align="center">
  <img src="images/milestones/PlayerNWeapons.png" alt="Player and Weapons added">
</p>

<p align="center">
  <img src="images/milestones/enemies_collisions.png" alt="Enemies
  and Collisions">
</p>

### Milestone 1 - The Feel Foundation

> Movement, dash, and auto-fire

- [X] Window opens at 1280×720 with Raylib and `rlImGui` initialized
- [X] WASD movement is normalized so diagonal movement is not faster
- [X] Spacebar triggers a `0.18s` dash with `0.25s` invulnerability
- [X] Invulnerability is visible through a white ring around the player
- [X] A projectile fires automatically every `0.4s`

### Milestone 2 - Swarms and Clean Deletion

> Enemy waves, spatial collisions, and performance

- [X] Enemies spawn outside the arena and move into view
- [X] Fast triangle swarmers, slow square tanks, and ranged hexagons render clearly
- [X] Hit enemies flash white for `0.07s`
- [ ] Killed enemies spawn a small burst of colored particles
- [X] `rlImGui` shows live entity count and frame time
- [X] The game remains smooth with `500+` enemies

### Milestone 3 - XP Gems and the Level-Up Draft

> Risk-reward progression and game-state pauses

- [ ] Defeated enemies drop `XpGem` instances with a `15s` lifetime
- [ ] Gems blink during their final `3s`
- [ ] Gems accelerate toward the player within the magnet radius
- [ ] The XP bar fills at the top of the screen
- [ ] Reaching `xp_to_next_level` opens `LevelUpDraftState`
- [ ] Three randomized upgrade choices appear
- [ ] Selecting an upgrade applies it and resumes `PlayingState`

### Milestone 4 - Weapons, Synergies, and Persistence

> Status effects, combos, and high scores

- [ ] `OrbitingBlade`, `HomingMissile`, `ChainLightning`, and `NovaPulse` operate independently
- [ ] Burn applies damage over time
- [ ] Chill applies a `40%` slow
- [ ] Shock applies arc damage
- [ ] `std::views::filter` supports homing-missile and chain-lightning target selection
- [ ] The combo meter rewards kills made within a `2s` window
- [ ] Combo milestones trigger bonuses
- [ ] Best survival time and kill count persist across restarts
