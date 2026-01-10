#!/bin/bash

name=$1

if [ -n "$name" ]; 
then
  echo "New project $name"
else
  name="newProject"
  echo "New project $name"
fi

mkdir ../Linux/$name
mkdir ../Linux/$name/obj
mkdir ../Linux/$name/src
cp {Makefile,run.sh} ../Linux/$name
cp main.c ../Linux/$name/src
