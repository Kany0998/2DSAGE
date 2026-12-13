-- Redneck: a stronger regular enemy. It shoots like Shrek's basic attack - a 3-pellet
-- shotgun aimed at the player - but the pellets are pitchforks.
-- make(x, y, difficulty): x, y is the centre, so it fits Level.placeables, Level.enemy_batches
-- and spawn_entity like the goblins and cacti.

-- What each difficulty does to its base stats (the shotgun itself stays the same)
local DIFFICULTY = {
	[1] = { hp = 1.0, damage = 1.0, xp = 1.0 },
	[2] = { hp = 1.6, damage = 1.5, xp = 2.0 },
	[3] = { hp = 2.4, damage = 2.0, xp = 4.0 },
}

local REDNECK = {
	texture = "redneck-idle",		-- 4 frames of 24 x 24
	attack = "redneck-attack",		-- 2 frames of 24 x 24
	bullet = "widly-bullet",
	frames = 4,
	attack_frames = 2,
	loot = "redneck_table",

	hp = 6000,
	xp = 500,

	-- shotgun, the same shape as Shrek's basic shot
	pellets = 3,
	spread_degrees = 30,
	shot_speed = 300,			-- px per second
	shot_every = 1.0,			-- seconds between volleys
	shot_seconds = 3,			-- pitchfork lifetime
	shot_damage = 200,			-- per pitchfork
	attack_tiles = 7,

	-- movement
	detection_tiles = 20,		-- keep it >= attack_tiles
	move_speed = 110,
}

local SIZE = 24		-- sprite frame px
local SCALE = 6

local function make(x, y, difficulty)
	local diff = DIFFICULTY[difficulty] or DIFFICULTY[1]
	local hp = math.floor(REDNECK.hp * diff.hp)
	local half = SIZE * SCALE / 2

	return {
		group = "enemies",
		components = {
			transform =
			{
				-- x, y is the centre; the transform wants the top-left corner
				position = { x = x - half, y = y - half },
				scale = { x = SCALE, y = SCALE },
				rotation = 0.0,
			},
			rigidbody =
			{
				velocity = { x = 0, y = 0 },
				mass = 6.0,
			},
			sprite =
			{
				texture_asset_id = REDNECK.texture,
				width = SIZE,
				height = SIZE,
				layer = 3,
				fixed = false,
				src_rect_x = 0,
				src_rect_y = 0,
			},
			animation =
			{
				num_frames = REDNECK.frames,
				speed_rate = 6,
				is_loop = true,
				only_when_moving = true,
				attack =
				{
					attack_texture_asset_id = REDNECK.attack,
					attack_frames = REDNECK.attack_frames,
					attack_speed_rate = 4,
				},
			},
			boxcollider =
			{
				-- the body only, not the pitchfork sticking out
				width = 14,
				height = 18,
				offset = { x = 4, y = 5 },
			},
			health =
			{
				health_points = hp,
				max_health_points = hp,
			},
			experience_reward =
			{
				experience = math.floor(REDNECK.xp * diff.xp),
			},
			sounds =
			{
				hurt = "enemy-hurt",
				death = "",
			},
			projectile_emitter =
			{
				-- only the length counts when aiming at the player: it is the pitchfork speed
				projectile_velocity = { x = REDNECK.shot_speed, y = 0 },
				projectile_duration = REDNECK.shot_seconds,
				repeat_frequency = REDNECK.shot_every,
				projectile_damage = math.floor(REDNECK.shot_damage * diff.damage),
				aim_at_player = true,
				attack_range = REDNECK.attack_tiles,
				friendly = false,
				projectile_texture = REDNECK.bullet,
				pellet_count = REDNECK.pellets,
				spread_degrees = REDNECK.spread_degrees,
			},
			movement_type =
			{
				type = "ground",
			},
			ai =
			{
				detection_range = REDNECK.detection_tiles,
				stop_distance = 2.0,
				leash_range = 140,
				move_speed = REDNECK.move_speed,
				patrol_radius = 3,
				patrol_pause = 2.0,
			},
			loot = { table = REDNECK.loot },
			boss_music = { music = "redneck-fight", engage_tiles = 20 },
		}
	}
end

return { make = make }
