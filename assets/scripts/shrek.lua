-- Shrek boss creation and behaviour, loaded in luaLoadLevel so every level load resets its state.
-- One attack at a time, in turns: basic -> rest -> special -> rest -> basic -> ...
-- Which specials can be picked depends on health:
--   100% - 90%  basic only: 3-pellet shotgun from the projectile emitter, boss walks
--   below 90%   + spin: rings of bullets around the boss, like the goblin boss
--   below 75%   + windmill: rotating arms of bullets
--   below 50%   + prongs: parallel bullets at the player, no spread, prongs_gap apart
-- During a special the boss stands still and the emitter is paused.
-- Angry (from angry_below, like the goblin boss): walks faster and closer, every bullet flies faster.
-- Summon (from summon_below, once): sawanna goblins appear on a circle around him.

local enemies = dofile("./assets/scripts/enemies.lua")

local WIDTH = 31	-- sprite frame px
local HEIGHT = 25
local SCALE = 6
local TILE = 16 * 4	-- tileSize * tileScale from luaLoadLevel1, used only for the engage distance

local BOSS = {
	bullet = "sawanna-goblin-bullet",

	-- health % triggers 0.00 - 1.00
	spin_below = 0.90,
	windmill_below = 0.75,
	prongs_below = 0.50,
	angry_below = 0.50,

	-- movement and basic shot, calm and angry
	calm_speed = 50,
	calm_stop = 3,			-- tiles
	angry_speed = 120,
	angry_stop = 1,
	shot_velocity = { x = 300, y = 0 },	-- basic emitter shot; only its length matters when aiming
	angry_bullet_speed_factor = 1.5,	-- applied to the basic shot and to every special bullet

	-- specials only start while the player is this close
	engage_tiles = 12,

	-- turn lengths in seconds
	basic_duration = 4.0,		-- the emitter shoots every repeat_frequency during it
	rest_duration = 0.8,		-- nothing is fired between two attacks

	-- spin: a full ring every burst_every seconds, the first bullet aimed at the player
	spin_duration = 4.0,
	spin_burst_every = 0.5,
	spin_bullets = 16,
	spin_speed = 250,
	spin_damage = { min = 100, max = 160 },

	-- windmill: arms around the boss, all fire together and turn a bit between shots
	windmill_duration = 5.0,
	windmill_arms = 4,
	windmill_shot_every = 0.20,
	windmill_turn_degrees_per_second = 90,
	windmill_speed = 300,
	windmill_damage = { min = 180, max = 220 },

	-- prongs: bullets flying side by side, prongs_gap px apart, straight at the player
	prongs_count = 10,
	prongs_volleys = 3,
	prongs_every = 1.2,
	prongs_gap = 10 * SCALE,
	prongs_speed = 400,
	prongs_damage = { min = 150, max = 220 },

	bullet_range_tiles = 14,

	-- summon, once, the first frame at or below summon_below health
	summon_below = 0.50,
	summon_count = 4,
	summon_tiles = 3,			-- how far from his centre they appear
	summon_difficulty = 3,		-- enemies.lua DIFFICULTY (1 - 3)
}

local boss_state = {}	-- one entry per boss, by entity id; local = reset on every load


local function shoot(entity, x, y, angle, speed, damage)
	spawn_projectile{
		owner = entity,
		x = x, y = y,
		velocity_x = math.cos(angle) * speed,
		velocity_y = math.sin(angle) * speed,
		damage = roll_damage(entity, damage.min, damage.max),
		range_tiles = BOSS.bullet_range_tiles,
		texture = BOSS.bullet,
	}
end


-- Angle from the boss to the player; 0 when there is no player
local function angle_to_player(boss_x, boss_y)
	local player_x, player_y, found = get_player_center()
	if not found then
		return 0
	end
	return math.atan(player_y - boss_y, player_x - boss_x)
end


-- speed_factor: 1 when calm, angry_bullet_speed_factor when angry

local function fire_ring(entity, speed_factor)
	local boss_x, boss_y = get_center(entity)
	local base = angle_to_player(boss_x, boss_y)
	for i = 0, BOSS.spin_bullets - 1 do
		local angle = base + i * (2 * math.pi / BOSS.spin_bullets)
		shoot(entity, boss_x, boss_y, angle, BOSS.spin_speed * speed_factor, BOSS.spin_damage)
	end
end


local function fire_windmill(entity, rotation, speed_factor)
	local boss_x, boss_y = get_center(entity)
	for i = 0, BOSS.windmill_arms - 1 do
		local angle = rotation + i * (2 * math.pi / BOSS.windmill_arms)
		shoot(entity, boss_x, boss_y, angle, BOSS.windmill_speed * speed_factor, BOSS.windmill_damage)
	end
end


-- Parallel shots: same direction, spread sideways along the line perpendicular to the aim
local function fire_prongs(entity, speed_factor)
	local boss_x, boss_y = get_center(entity)
	local angle = angle_to_player(boss_x, boss_y)
	local side_x, side_y = -math.sin(angle), math.cos(angle)
	local middle = (BOSS.prongs_count - 1) / 2

	for i = 0, BOSS.prongs_count - 1 do
		local offset = (i - middle) * BOSS.prongs_gap
		shoot(entity, boss_x + side_x * offset, boss_y + side_y * offset, angle, BOSS.prongs_speed * speed_factor, BOSS.prongs_damage)
	end
end


local function player_in_range(entity)
	local boss_x, boss_y = get_center(entity)
	local player_x, player_y, found = get_player_center()
	if not found then
		return false
	end
	local dx, dy = player_x - boss_x, player_y - boss_y
	local range = BOSS.engage_tiles * TILE
	return dx * dx + dy * dy <= range * range
end


-- Specials the boss may use at this health
local function unlocked_specials(ratio)
	local list = {}
	if ratio <= BOSS.spin_below then table.insert(list, "spin") end
	if ratio <= BOSS.windmill_below then table.insert(list, "windmill") end
	if ratio <= BOSS.prongs_below then table.insert(list, "prongs") end
	return list
end


-- Random special, never the same one twice in a row when there is a choice
local function pick_special(list, last)
	if #list > 1 then
		local choices = {}
		for _, kind in ipairs(list) do
			if kind ~= last then table.insert(choices, kind) end
		end
		list = choices
	end
	return list[math.random(#list)]
end


-- Every turn starts here, so only one attack is ever running
local function start_turn(entity, state, kind)
	state.attack = kind
	state.shot_left = 0		-- first volley right away

	if kind == "basic" then
		state.attack_left = BOSS.basic_duration
		set_ai_paused(entity, false)
		set_emitter_paused(entity, false)
		set_sprite_animation(entity, "shrek-idle", 1, 1, true)
		return
	end

	set_emitter_paused(entity, true)

	if kind == "rest" then
		state.attack_left = BOSS.rest_duration
		set_ai_paused(entity, false)
		set_sprite_animation(entity, "shrek-idle", 1, 1, true)
		return
	end

	-- a special: stand still and attack
	set_ai_paused(entity, true)
	set_sprite_animation(entity, "shrek-attack", 1, 1, false)
	state.last_special = kind

	if kind == "spin" then
		state.attack_left = BOSS.spin_duration
	elseif kind == "windmill" then
		state.attack_left = BOSS.windmill_duration
		local boss_x, boss_y = get_center(entity)
		state.rotation = angle_to_player(boss_x, boss_y)
	else
		state.attack_left = BOSS.prongs_volleys * BOSS.prongs_every
	end
end


-- What comes after the turn that just ended
local function next_turn(entity, state, ratio, engaged)
	if state.attack ~= "rest" then
		state.after_rest = (state.attack == "basic") and "special" or "basic"
		start_turn(entity, state, "rest")
		return
	end

	local specials = unlocked_specials(ratio)
	if state.after_rest == "special" and engaged and #specials > 0 then
		start_turn(entity, state, pick_special(specials, state.last_special))
	else
		start_turn(entity, state, "basic")
	end
end


local function summon(entity)
	if spawn_entity == nil then
		print("shrek: spawn_entity is not bound in C++ yet, nothing summoned")
		return
	end

	local boss_x, boss_y = get_center(entity)
	local distance = BOSS.summon_tiles * TILE

	for i = 0, BOSS.summon_count - 1 do
		local angle = i * (2 * math.pi / BOSS.summon_count)
		local x = boss_x + math.cos(angle) * distance
		local y = boss_y + math.sin(angle) * distance
		spawn_entity(enemies.sawanna_goblin(x, y, BOSS.summon_difficulty))
	end
end


local function update(entity, delta_time, elapsed_ms)
	local id = entity:get_id()
	local state = boss_state[id]

	if state == nil then
		state = { attack = "basic", attack_left = BOSS.basic_duration, shot_left = 0, rotation = 0, after_rest = "special", last_special = nil, angry = false, summoned = false }
		boss_state[id] = state
	end

	local hp, max_hp = get_health(entity)
	local ratio = hp / math.max(max_hp, 1)
	local engaged = player_in_range(entity)


	-- angry phase, triggered once on the first frame at or below angry_below
	if not state.angry and ratio <= BOSS.angry_below then
		state.angry = true
		local factor = BOSS.angry_bullet_speed_factor
		set_ai_movement(entity, BOSS.angry_speed, BOSS.angry_stop)
		set_projectile_velocity(entity, BOSS.shot_velocity.x * factor, BOSS.shot_velocity.y * factor)
	end

	-- summon, triggered once on the first frame at or below summon_below
	if not state.summoned and ratio <= BOSS.summon_below then
		state.summoned = true
		summon(entity)
	end

	local speed_factor = state.angry and BOSS.angry_bullet_speed_factor or 1

	-- end of the turn first, so a turn never fires one volley too many on its last frame
	state.attack_left = state.attack_left - delta_time
	if state.attack_left <= 0 then
		next_turn(entity, state, ratio, engaged)
	end

	-- fire for the current turn; basic and rest need nothing here (the emitter does basic)
	if state.attack == "spin" or state.attack == "windmill" or state.attack == "prongs" then
		set_velocity(entity, 0, 0)
		state.shot_left = state.shot_left - delta_time

		if state.attack == "windmill" then
			state.rotation = state.rotation + math.rad(BOSS.windmill_turn_degrees_per_second) * delta_time
		end

		if state.shot_left <= 0 then
			if state.attack == "spin" then
				state.shot_left = BOSS.spin_burst_every
				fire_ring(entity, speed_factor)
			elseif state.attack == "windmill" then
				state.shot_left = BOSS.windmill_shot_every
				fire_windmill(entity, state.rotation, speed_factor)
			else
				state.shot_left = BOSS.prongs_every
				fire_prongs(entity, speed_factor)
			end
		end
	end
end

local detection_range = 40

-- x, y is the centre (what the editor's placeables pass)
local function make(x, y)
	return {
		group = "enemies",
		tag = "shrek",
		components =
		{
			transform =
			{
				-- the transform wants the top-left corner
				position = { x = x - WIDTH * SCALE / 2, y = y - HEIGHT * SCALE / 2 },
				scale = { x = SCALE, y = SCALE },
				rotation = 0.0,
			},
			rigidbody =
			{
				velocity = { x = 0, y = 0 },
				mass = 20.0,
			},
			sprite =
			{
				texture_asset_id = "shrek-idle",
				width = WIDTH,
				height = HEIGHT,
				layer = 8,
				fixed = false,
				src_rect_x = 0,
				src_rect_y = 0,
			},
			animation =
			{
				num_frames = 1,		-- shrek_idle.png and shrek_attack.png are single 31x25 frames
				speed_rate = 1,
				is_loop = true,
				only_when_moving = true,
				attack =
				{
					attack_texture_asset_id = "shrek-attack",
					attack_frames = 1,
					attack_speed_rate = 2,
				},
			},
			boxcollider =
			{
				width = 14,
				height = 10,
				offset = { x = 10, y = 10 },
			},
			health =
			{
				health_points = 100000,
				max_health_points = 100000,
			},
			experience_reward =
			{
				experience = 50000,
			},
			sounds =
			{
				hurt = "enemy-hurt",
				death = "goblin-idle-3",
				idle = "goblin-idle-1",
				idle_min_seconds = 5,
				idle_max_seconds = 12,
			},
			-- basic attack: 3-pellet shotgun at the player, unpaused only during the basic turn
			projectile_emitter =
			{
				projectile_velocity = { x = BOSS.shot_velocity.x, y = BOSS.shot_velocity.y },
				projectile_duration = 10,
				repeat_frequency = 1.0,
				projectile_damage = 200,
				aim_at_player = true,
				attack_range = 12,
				friendly = false,
				projectile_texture = BOSS.bullet,
				pellet_count = 3,
				spread_degrees = 30,
			},
			movement_type =
			{
				type = "ground",
			},
			ai =
			{
				detection_range = detection_range,
				stop_distance = BOSS.calm_stop,
				leash_range = 150,
				move_speed = BOSS.calm_speed,
				patrol_radius = 90,
				patrol_pause = 2.0,
			},
			always_active = {},
			on_update_script =
			{
				[0] = update,
			},
			loot = { table = "goblin_boss" },
			boss_music = { music = "shrek-fight", engage_tiles = detection_range },
		}
	}
end

return { make = make }
