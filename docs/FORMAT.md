# What a written package contains

This describes the files this library writes. It is based on looking at clip
packages exported by Nuendo and on importing written packages into Nuendo 15.
It is not an official description of the format.

## Container

A package is one file:

1. The 25 bytes `Steinberg Resource File\r\n`.
2. The bytes of every member, one after another, stored as they are.
3. An index with one record per directory or member.
4. A 48-byte trailer: 32 zero bytes, then three little-endian 32-bit numbers
   (index size in bytes, number of records, the value 48) and the four bytes
   `SRF3`.

An index record is a little-endian 32-bit kind, a 64-bit offset from the start
of the file, a 64-bit size, and the name as zero-terminated UTF-8.

| Kind | Meaning | Offset and size |
|---|---|---|
| 9 | Enter a directory; the name `..` leaves it | 0 |
| 10 | A stored member | Where its bytes are |

A member name that contains characters outside ASCII is listed behind a UTF-8
byte order mark (`EF BB BF`). The layout refers to the same member without it.

Members are written in this order:

```
Audio/<name>-<hash>.wav     one per sound
AudioPreview/audiopreview.ogg
package.xml
```

## Sounds

Each sound is a 24-bit stereo PCM WAVE file at the package sample rate.

Its member name is the layer name made safe for a file name, followed by a
hash of the audio. Nuendo treats two members that share a package identity
and a name as the same media: a second package with a member of the same name
plays the audio of the first one. All packages written here share one identity
(see below), so the hash keeps different audio under different names. Layers
with the same name and the same audio share one member.

## Mix preview

`AudioPreview/audiopreview.ogg` holds a stereo mix of all layers at their
positions, scaled down when the sum would clip. By default it is Ogg Vorbis,
as in packages exported by Nuendo. It can be written as 24-bit WAVE under the
same member name instead; Nuendo imports such a package, but its own media
browser does not audition it.

## Layout

`package.xml` describes the arrangement:

- one `MAudioTrackEvent` per layer, holding the track name and one
  `MAudioEvent`;
- the event carries `Start` (seconds on the package timeline), `Length`
  (frames), a `Description` (the layer name), and a reference to its
  `PAudioClip`;
- the `PAudioClip` names the member (`FNPath`) under
  `srf:\\<identity>\Audio\`, and its `AudioFile` gives the frame count, rate,
  sample size and channel layout.

### Identity and the source start

The header of the layout carries the package identity (`UID_1` to `UID_4`) and
a timeline range (`ppqEnd`, `barsEnd`, `secondsEnd`). Each event also carries an
`Offset` that tells Nuendo at which frame of the source it starts playing. The
stored value is not the plain frame number: it differs from package to package.

This library does not derive that value. It takes the identity, the timeline
range and the `Offset` of an event that plays from the first frame from one
package exported by Nuendo, and writes them unchanged into every package. As a
result:

- every layer plays from the first frame of its sound;
- all written packages share one identity, and the member path uses it;
- the timeline range in the header is fixed and does not follow the length of
  the content. Content longer than that range imports at full length.

The member path must use the same identity as the header. A package whose
member path used a different one was rejected by Nuendo as invalid media.
