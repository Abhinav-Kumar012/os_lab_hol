#!/bin/bash 
echo "file name"
read filename
strace mkfifo $filename