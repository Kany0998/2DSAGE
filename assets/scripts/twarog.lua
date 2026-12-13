local TWAROG = {
	twarog = {
		texture = "twarog-chudy-idle", attack = "twarog-chudy-attack",
		bullet = "bullet-texture", loot = "chudy_table",
		hp = 2000, damage = 200, xp = 1000,
	}
}


local WIDTH = 16    -- sprite frame px
local HEIGHT = 32
local SCALE = 4

local function make_twarog(kind, x, y)
	local twarog = TWAROG[kind]
	local hp = twarog.hp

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
				texture_asset_id = twarog.texture,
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
					attack_texture_asset_id = twarog.attack, 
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
				experience = twarog.xp 
			},
			sounds = 
			{
				hurt = "enemy-hurt", 
				death = "goblin-idle-3", 
				idle = "goblin-idle-1",
				idle_min_seconds = 5, 
				idle_max_seconds = 12,
			},
			projectile_emitter = {
				projectile_velocity = { x = 350, y = 100 },
				projectile_duration = 10,
				repeat_frequency = 0.4,
				projectile_damage = twarog.damage,
				aim_at_player = true,
				attack_range = 10,
				friendly = false,
				projectile_texture = twarog.bullet,
				pellet_count = 3,
				spread_degrees = 40
			},
			movement_type = 
			{ 
				type = "ground" 
			},
			ai = 
			{
				detection_range = 15, 
				stop_distance = 1.0, 
				leash_range = 140,
				move_speed = 100, 
				patrol_radius = 3, 
				patrol_pause = 2.0,
			},
			loot = 
			{ 
				table = twarog.loot 
			},
			boss_music = { music = "chudy-fight", engage_tiles = 15 },
		}
	}
end


return {
	twarog_chudy  = function(x, y) return make_twarog("twarog",  x, y) end
}