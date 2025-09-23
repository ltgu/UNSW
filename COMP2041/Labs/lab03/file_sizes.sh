#!/bin/dash

for file in * .[!.]* ..?*; do
    if [ ! -f "$file" ]; then
        continue
    fi

    lines=$(wc -l < "${file}")

    if test "${lines}" -lt 10 1>&2
    then
        small_files="${small_files} ${file}"
    elif test "${lines}" -lt 100 1>&2
    then
        medium_files="${medium_files} ${file}"
    else
        large_files="${large_files} ${file}"
    fi
done

echo "Small files:${small_files}"
echo "Medium-sized files:${medium_files}"
echo "Large files:${large_files}"

exit 0