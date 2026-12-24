# Engine reference

Every class, method, signal and project setting of Godot 4.8.stable.official.6b1d9928d. Look a call up here before you use it for the first time. Memory mixes versions up.

```bash
# one method, with its description
grep -n -A12 'name="body_test_motion"' docs/engine-api/doc/classes/PhysicsServer3D.xml

# who has a method of this name
grep -rl 'name="cast_motion_into"' docs/engine-api
```

`@GDScript.xml` and `@GlobalScope.xml` hold the built-in functions. `ProjectSettings.xml` holds every setting with its default.

**Where it comes from.** `godot --headless --doctool` writes names, types and defaults, and leaves the descriptions empty. The descriptions come from the source archive of the same release, checked against its published checksum. Running the engine's own dump over them changes no byte, so both speak about the same engine. `tools/check` repeats that comparison.

**After an engine change.** Unpack `doc/classes`, `modules/*/doc_classes` and `platform/*/doc_classes` from the new source archive here, then run `godot --headless --doctool docs/engine-api`.

Copyright the Godot Engine contributors, MIT licence, in `LICENSE.txt`.
