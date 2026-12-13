local CATSON = {
	catson = {
		texture = "catson-idle", attack = "catson-attack",
		bullet = "catsino-sword-bullet", loot = "catsino_table",
		hp = 5000, damage = 150, xp = 5000,
	}
}


local WIDTH = 22    -- sprite frame px
local HEIGHT = 17
local SCALE = 4

local function make_catson(kind, x, y)
	local catson = CATSON[kind]
	local hp = catson.hp

	return {
		group = "enemies",
		components = {
			transform = 
			{
				-- x, y is the centre; the transform wants the top-left corner
				position = 
				{ 
					x = x - WIDTH * SCALE / 2,
					y = y - HEIGHT * SCALE / 2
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
			sprite = {
				texture_asset_id = catson.texture,
				width = WIDTH,
				height = HEIGHT,
				layer = 8, 
				fixed = false,
				src_rect_x = 0, 
				src_rect_y = 0,
			},
			animation = 
			{
				num_frames = 4, 
				speed_rate = 4, 
				is_loop = true, 
				only_when_moving = true,
				attack = 
				{ 
					attack_texture_asset_id = catson.attack, 
					attack_frames = 2,
					attack_speed_rate = 2 
				},
			},
			boxcollider = 
			{ 
				width = WIDTH,
				height = HEIGHT,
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
				experience = catson.xp 
			},
			sounds = 
			{
				hurt = "enemy-hurt", 
				death = "cat-sound", 
				idle = "cat-sound",
				idle_min_seconds = 5, 
				idle_max_seconds = 12,
			},
			projectile_emitter = {
				projectile_velocity = { x = 400, y = 100 },
				projectile_duration = 10,
				repeat_frequency = 1.5,
				projectile_damage = catson.damage,
				aim_at_player = true,
				attack_range = 10,
				friendly = false,
				projectile_texture = catson.bullet,
				pellet_count = 7,
				spread_degrees = 90
			},
			movement_type = 
			{ 
				type = "ground" 
			},
			ai = 
			{
				detection_range = 16, 
				stop_distance = 1.0, 
				leash_range = 20,
				move_speed = 100, 
				patrol_radius = 3, 
				patrol_pause = 2.0,
			},
			loot = 
			{ 
				table = catson.loot 
			},
		}
	}
end


return {
	catson_make  = function(x, y) return make_catson("catson",  x, y) end
}