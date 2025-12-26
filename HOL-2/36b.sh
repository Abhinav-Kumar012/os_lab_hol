#!/bin/bash 
echo "file name"
read filename
strace mknod $filename p