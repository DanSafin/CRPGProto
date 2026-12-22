#pragma once

#include "Components.hpp"
#include <vector>
#include <unordered_map>
#include <memory>
#include <cstdint>


using Entity = uint32_t;

class Registry
{
private:
	Entity nextEntityId = 0;

	std::unordered_map<Entity, PositionComponent> positionComponents;
	std::unordered_map<Entity, HealthComponent> healthComponents;
	std::unordered_map<Entity, CombatStatsComponent> combatStatsComponents;
	std::unordered_map<Entity, WeaponComponent> weaponComponents;
	std::unordered_map<Entity, MovementComponent> movementComponents;
	std::unordered_map<Entity, SpeakerComponent> speakerComponents;

public:
	Registry() = default;

	Entity createEntity();

	void assignPosition(Entity entity, int x, int y);
	void assignHealth(Entity entity, int hp);
	void assignCombatStats(Entity entity, const std::string& name, int semangat, const std::string& arch, Faction defFaction = Faction::NEUTRAL, Faction faction = Faction::NEUTRAL);
	void assignMovement(Entity entity, int maxSteps);
	void assignWeapon(Entity entity, const std::string& name, int bonusDmg, int range);
	void assignSpeaker(Entity entity);

	PositionComponent* getPosition(Entity entity);
	HealthComponent* getHealth(Entity entity);
	CombatStatsComponent* getCombatStats(Entity entity);
	MovementComponent* getMovement(Entity entity);
	std::vector<Entity> getCombatants() const;
	std::vector<Entity> getActors() const;
	std::vector<Entity> getEntitiesByFaction(Faction faction) const;
	std::vector<Entity> getLivingEntitiesByFaction(Faction faction) const;
	WeaponComponent* getWeapon(Entity entity);
	std::vector<Entity> getTalkable() const;
};