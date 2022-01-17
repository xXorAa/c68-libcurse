#! /bin/bash

NIXDIR="$1"
QDOSDIR="$2"

if [ ! -d $QDOSDIR ]; then
	echo "Make destination"
	mkdir $QDOSDIR
fi

for nixfile in `find $NIXDIR -maxdepth 1`; do
	qdosfile=${nixfile//\./_}
	qdosfile=${qdosfile##*/}
	cp -v "$nixfile" "$QDOSDIR/$qdosfile"
done

