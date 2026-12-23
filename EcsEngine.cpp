#include "EcsEngine.hpp"

Entity Registry::createEntity() { return nextEntityId++; }

void Registry::assignPosition(Entity entity, int x, int y)
{
	positionComponents[entity] = PositionComponent{ x, y , x, y, -1.0f, -1.0f };
}

void Registry::assignHealth(Entity entity, int hp)
{
	healthComponents[entity] = HealthComponent{ hp,hp };
}

void Registry::assignCombatStats(Entity entity, const std::string& name, int semangat, const std::string& arch, Faction defFaction, Faction faction)
{
	combatStatsComponents[entity] = CombatStatsComponent{ name, semangat, arch, false, defFaction, faction };
}

void Registry::assignMovement(Entity entity, int maxSteps)
{
	movementComponents[entity] = MovementComponent{ maxSteps, maxSteps };
}

void Registry::assignWeapon(Entity entity, const std::string& name, int bonusDmg, int range)
{
	weaponComponents[entity] = WeaponComponent{ name, bonusDmg, range };
}

void Registry::assignSpeaker(Entity entity)
{
	speakerComponents[entity] = SpeakerComponent::TALKABLE;
}

PositionComponent* Registry::getPosition(Entity entity)
{
	return positionComponents.contains(entity) ? &positionComponents[entity] : nullptr;
}

HealthComponent* Registry::getHealth(Entity entity)
{
	return healthComponents.contains(entity) ? &healthComponents[entity] : nullptr;
}

CombatStatsComponent* Registry::getCombatStats(Entity entity)
{
	return combatStatsComponents.contains(entity) ? &combatStatsComponents[entity] : nullptr;
}

MovementComponent* Registry::getMovement(Entity entity)
{
	return movementComponents.contains(entity) ? &movementComponents[entity] : nullptr;
}

std::vector<Entity> Registry::getCombatants() const
{
	std::vector<Entity> combatants;
	for (const auto& [entity, stats] : combatStatsComponents)
	{
		if (stats.faction == Faction::NEUTRAL) continue;
		auto hp = healthComponents.find(entity);
		if (hp != healthComponents.end() && hp->second.isDead) continue;
		combatants.push_back(entity);
	}
	return combatants;
}

std::vector<Entity> Registry::getActors() const
{
	std::vector<Entity> actors;
	for (const auto& [entity, pos] : positionComponents)
	{
		actors.push_back(entity);
	}
	return actors;
}

std::vector<Entity> Registry::getEntitiesByFaction(Faction faction) const
{
	std::vector<Entity> factionlist;
	for (const auto& [entity, stats] : combatStatsComponents)
	{
		if (stats.faction != faction) continue;
		factionlist.push_back(entity);
	}
	return factionlist;
}

std::vector<Entity> Registry::getLivingEntitiesByFaction(Faction faction) const
{
	std::vector<Entity> factionlist;
	for (const auto& [entity, stats] : combatStatsComponents)
	{
		if (stats.faction != faction) continue;
		auto hp = healthComponents.find(entity);
		if (hp != healthComponents.end() && hp->second.isDead) continue;
		factionlist.push_back(entity);
	}
	return factionlist;
}

WeaponComponent* Registry::getWeapon(Entity entity)
{
	return weaponComponents.contains(entity) ? &weaponComponents[entity] : nullptr;
}

std::vector<Entity> Registry::getTalkable() const
{
	std::vector<Entity> speakerlist;
	for (const auto& [entity, talkable] : speakerComponents)
	{
		auto hp = healthComponents.find(entity);
		if (hp != healthComponents.end() && hp->second.isDead) continue;
		speakerlist.push_back(entity);
	}
	return speakerlist;
}