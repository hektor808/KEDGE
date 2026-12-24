extends Node
## Starts the rig. Everything after the lone `--` on the command line is read here.

const MAP := "res://maps/ten_brushes.map"


func _ready() -> void:
	var args := _user_args()
	var map := MapLoader.build(args.get("map", MAP), args.get("textures", ""))
	add_child(map)
	var solids := map.find_children("*", "CollisionShape3D", true, false).size()
	print("KEDGE is up: %s, %d solids from %s" % [Engine.get_version_info().string, solids, map.global_map_file])


## `--map=/some/where.map` becomes {"map": "/some/where.map"}, and a bare `--verify` {"verify": ""}.
func _user_args() -> Dictionary[String, String]:
	var args: Dictionary[String, String] = {}
	for arg: String in OS.get_cmdline_user_args():
		args[arg.trim_prefix("--").get_slice("=", 0)] = arg.get_slice("=", 1) if "=" in arg else ""
	return args
