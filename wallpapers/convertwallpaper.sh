#!/bin/sh

mkdir -p input output

echo -e "palettes:
  - name: bgpalette
    max-entries: 128
    images: automatic

converts:
  - name: background1
    palette: bgpalette
    palette-offset: 64
    compress: zx7
    width-and-height: false
    images:
      - " $1 "\n\noutputs:
  - type: appvar
    palettes:
      - bgpalette
    converts:
      - background1
    directory: '../output'
    prepend-palette-sizes: true
    name:" $2 "\n    header-string: NUTSHELLWALL
    archived: true" > input/convimg.yaml

cd input
convimg
cd ..
