#!/bin/bash

echo 'Running generator...'

cd ..
uv run -m src.configs.generator.generator "$@"
cd scripts
