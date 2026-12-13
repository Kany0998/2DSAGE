-- Desert cacti. Same shape as enemies.lua: each maker builds one entity table and is called
-- with the enemy's centre and a difficulty - by the engine (Level.enemy_batches), by the
-- editor (Level.placeables) or by a script (spawn_entity, e.g. the cactus boss's summon).

-- What each difficulty does to a cactus's base stats
local DIFFICULTY = {
	[1] = { hp = 1.0, damage = 1.0, xp = 1.0, pellet = 1, deg_spread = 0.0 },	-- easy
	[2] = { hp = 1.6, damage = 2.0, xp = 2.0, pellet = 2, deg_spread = 10.0 },	-- medium
	[3] = { hp = 2.4, damage = 3.0, xp = 4.0, pellet = 3, deg_spread = 15.0 },	-- hard
}

-- Everything that differs between cactus types
local CACTI = {
	cactus = {
		texture = "cactus-idle", attack = "cactus-idle",
		bullet = "cactus-bullet", loot = "cactus",
		frames = 2,
		hp = 2000, damage = 100, xp = 150,
	},
}

local SIZE = 16		-- sprite frame px
local SCALE = 4

local function make_cactus(kind, x, y, difficulty)
	local cactus = CACTI[kind]
	local diff = DIFFICULTY[difficulty] or DIFFICULTY[1]
	local hp = math.floor(cactus.hp * diff.hp)

	return {
		group = "enemies",
		components = {
			transform =
			{
				-- x, y is the centre; the transform wants the top-left corner
				position =
				{
					x = x - SIZE * SCALE / 2,
					y = y - SIZE * SCALE / 2
				},
				scale =
				{
					x = SCALE,
					y = SCALE
				},
				rotation = 0.0,
			},
			rigidbody =
			{
				velocity =
				{
					x = 0,
					y = 0
				},
				mass = 4.0
			},
			sprite =
			{
				texture_asset_id = cactus.texture,
				width = SIZE,
				height = SIZE,
				layer = 3,
				fixed = false,
				src_rect_x = 0,
				src_rect_y = 0,
			},
			animation =
			{
				num_frames = cactus.frames,
				speed_rate = 4,
				is_loop = true,
				only_when_moving = true,
				attack =
				{
					attack_texture_asset_id = cactus.attack,
					attack_frames = 1,
					attack_speed_rate = 2
				},
			},
			boxcollider =
			{
				width = SIZE,
				height = SIZE,
				offset =
				{
					x = 0,
					y = 0
				}
			},
			health =
			{
				health_points = hp,
				max_health_points = hp
			},
			experience_reward =
			{
				experience = math.floor(cactus.xp * diff.xp)
			},
			sounds =
			{
				hurt = "enemy-hurt",
				death = "",		-- TODO: a cactus death sound
			},
			projectile_emitter =
			{
				projectile_velocity = { x = 300, y = 100 },
				projectile_duration = 10,
				repeat_frequency = 1,
				projectile_damage = math.floor(cactus.damage * diff.damage),
				aim_at_player = true,
				attack_range = 4,
				friendly = false,
				projectile_texture = cactus.bullet,
				pellet_count = diff.pellet,
				spread_degrees = diff.deg_spread
			},
			movement_type =
			{
				type = "ground"
			},
			ai =
			{
				detection_range = 6,
				stop_distance = 1.0,
				leash_range = 20,
				move_speed = 100,
				patrol_radius = 3,
				patrol_pause = 2.0,
			},
			loot =
			{
				table = cactus.loot
			},
		}
	}
end

return {
	cactus = function(x, y, difficulty) return make_cactus("cactus", x, y, difficulty) end,
}
