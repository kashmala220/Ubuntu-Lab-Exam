#!/bin/bash

echo "Enter filename:"
read file

if [ -f "$file" ]
then
    echo "File found!"
    cat "$file"
else
    echo "File not found"
fi
