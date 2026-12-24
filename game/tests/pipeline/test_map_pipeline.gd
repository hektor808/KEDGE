extends GutTest
## The level pipeline: a text file from TrenchBroom becomes solid ground.

const MAP := "res://maps/ten_brushes.map"

var _outside: String


func before_all() -> void:
	_outside = OS.get_temp_dir().path_join("kedge_outside_%d" % OS.get_process_id())
	assert_eq(DirAccess.make_dir_recursive_absolute(_outside), OK)


func after_all() -> void:
	for file: String in DirAccess.get_files_at(_outside):
		assert_eq(DirAccess.remove_absolute(_outside.path_join(file)), OK)
	assert_eq(DirAccess.remove_absolute(_outside), OK)


func test_the_editor_imports_the_map() -> void:
	assert_true(load(MAP) is QuakeMapFile)


func test_ten_brushes_become_ten_solids() -> void:
	var map: FuncGodotMap = autofree(MapLoader.build(MAP))
	assert_eq(_solids(map).size(), 10)


func test_a_map_from_outside_the_project_is_the_same_map() -> void:
	var ours: FuncGodotMap = autofree(MapLoader.build(MAP))
	var theirs: FuncGodotMap = autofree(MapLoader.build(_copy_outside(MAP, "stranger.map")))
	var our_solids := _solids(ours)
	var their_solids := _solids(theirs)
	assert_eq(their_solids.size(), our_solids.size())
	for i: int in our_solids.size():
		assert_eq(their_solids[i].points, our_solids[i].points, "brush %d" % i)
	assert_eq(_mesh(theirs).get_faces(), _mesh(ours).get_faces())


func test_a_map_from_outside_brings_its_own_texture() -> void:
	var text := FileAccess.get_file_as_string(MAP).replace(" temp ", " brought_along ")
	var map_path := _outside.path_join("textured.map")
	var file := FileAccess.open(map_path, FileAccess.WRITE)
	assert_true(file.store_string(text))
	file.close()
	var image := Image.create_empty(32, 32, false, Image.FORMAT_RGB8)
	image.fill(Color.GREEN)
	assert_eq(image.save_png(_outside.path_join("brought_along.png")), OK)
	var map: FuncGodotMap = autofree(MapLoader.build(map_path, _outside))
	var material: StandardMaterial3D = _mesh(map).surface_get_material(0)
	assert_eq(material.albedo_texture.get_image().get_pixel(5, 5), Color.GREEN)


func test_you_can_stand_on_the_floor_the_ramp_and_the_platform() -> void:
	var map: FuncGodotMap = add_child_autofree(MapLoader.build(MAP))
	await wait_physics_frames(2)
	var space := map.get_world_3d().direct_space_state
	assert_almost_eq(_ground_at(space, 0.0, -6.0), 0.0, 0.001, "floor")
	assert_almost_eq(_ground_at(space, -5.5, 4.0), 1.0, 0.001, "half way up the ramp")
	assert_almost_eq(_ground_at(space, -5.5, 8.0), 2.0, 0.001, "platform")


func _ground_at(space: PhysicsDirectSpaceState3D, x: float, z: float) -> float:
	var ray := PhysicsRayQueryParameters3D.create(Vector3(x, 10, z), Vector3(x, -10, z))
	var hit := space.intersect_ray(ray)
	assert_false(hit.is_empty(), "nothing solid under %s, %s" % [x, z])
	var point: Vector3 = hit.get("position", Vector3.INF)
	return point.y


func _copy_outside(path: String, name: String) -> String:
	var copy := _outside.path_join(name)
	var file := FileAccess.open(copy, FileAccess.WRITE)
	assert_true(file.store_string(FileAccess.get_file_as_string(path)))
	file.close()
	return copy


func _solids(map: FuncGodotMap) -> Array[ConvexPolygonShape3D]:
	var solids: Array[ConvexPolygonShape3D] = []
	for node: Node in map.find_children("*", "CollisionShape3D", true, false):
		solids.append((node as CollisionShape3D).shape as ConvexPolygonShape3D)
	return solids


func _mesh(map: FuncGodotMap) -> ArrayMesh:
	var found := map.find_children("*", "MeshInstance3D", true, false)
	return (found[0] as MeshInstance3D).mesh as ArrayMesh
