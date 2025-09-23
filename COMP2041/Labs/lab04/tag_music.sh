#!/bin/dash

for album_path in "$@"
do
    album=$(basename "$album_path")
    year=$(echo "$album" | sed -E "s/.* //")

    for mp3_path in "$album_path"/*.mp3
    do
        mp3=$(basename "$mp3_path" .mp3)
        track=$(echo "$mp3" | sed -E "s/ - .*//")
        title=$(echo "$mp3" | sed -E "s/^[0-9]* - //; s/ - .*//")
        artist=$(echo "$mp3" | sed -E "s/.* - //")
        id3 -t "$title" -T "$track" -a "$artist" -A "$album" -y "$year" "$mp3_path" > /dev/null
    done
done