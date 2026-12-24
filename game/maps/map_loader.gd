class_name MapLoader
## Turns a .map into nodes when a level loads. Our maps and a stranger's take the same path, so a
## mod never needs anything that only the editor can do.

const SETTINGS: FuncGodotMapSettings = preload("res://maps/map_settings.tres")


## `map_path` is inside the project or anywhere on the disk. `texture_dir` holds the PNG files that
## came with a map from outside. A texture the project already has wins over one with the same name.
static func build(map_path: String, texture_dir: String = "") -> FuncGodotMap:
	var map := FuncGodotMap.new()
	map.name = map_path.get_file().get_basename()
	map.map_settings = SETTINGS.duplicate()
	if not texture_dir.is_empty():
		map.map_settings.texture_wads = [_read_textures(texture_dir)]
	map.global_map_file = map_path
	map.build()
	if map.get_child_count() == 0:
		push_error("%s built nothing" % map_path)
	return map


## FuncGodot reads outside textures only from a Quake WAD, so loose PNG files are handed over as one.
static func _read_textures(dir: String) -> QuakeWadFile:
	var textures: Dictionary[String, ImageTexture] = {}
	for file: String in DirAccess.get_files_at(dir):
		if file.get_extension().to_lower() != "png":
			continue
		var image := Image.load_from_file(dir.path_join(file))
		if image == null:
			push_error("%s is not a picture" % dir.path_join(file))
			continue
		image.generate_mipmaps()
		textures[file.get_basename().to_lower()] = ImageTexture.create_from_image(image)
	return QuakeWadFile.new(textures)
