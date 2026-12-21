# MIDI score conversion

The game builds its score objects from the Standard MIDI Files in
`sound/songs/midi` and their options in `midi.cfg`.

To export an assembled M4A score as a Format 1 MIDI file, use the same
`mid2agb` executable that the game build uses. For an existing score object,
start with the second command.

```sh
arm-none-eabi-as -mcpu=arm7tdmi -I sound --defsym REGION_JP=1 -o song.o song.s
tools/mid2agb/mid2agb --export-midi song.o song.mid
```

The exporter prints the options for compiling the MIDI back to assembly. For
an object with several global song labels, supply the desired symbol after
`song.mid`. The exporter reads a single relocatable score object and uses
its track pointers, labels and voicegroup reference.

The exported MIDI contains the notes, controller changes, programs and tempos
of one pass through the score. Standard MIDI applications can edit these events.
The instrument programs refer to the game's voicegroup.

Keep the `M4A:` markers when editing a score that needs to round-trip.
They describe wait boundaries, pattern calls, jumps and tied notes. Pattern
playback copies contain ordinary MIDI events for auditioning. Edit the
definition and its copies together so the compiler can fold them back into
the same pattern.
