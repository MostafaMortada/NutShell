#!/bin/sh

echo -e "palettes:
  - name: bgpalette
    max-entries: 127
    images: automatic

converts:
  - name: background1
    palette: bgpalette
    palette-offset: 128
    compress: zx7
    width-and-height: false
    images:
      - " $1 "\n\noutputs:
  - type: appvar
    palettes:
      - bgpalette
    converts:
      - background1
    prepend-palette-sizes: true
    directory: wallpapers/converted_appvars/
    name:" $2 "\n    header-string: NUTSHELLWALL
    archived: true" > convimg.yaml

convimg
rm convimg.yaml convimg.yaml.lst
