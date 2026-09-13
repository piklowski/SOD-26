#!/usr/bin/env bash

ps -aux | grep firefox > firefox.txt
ec -l firefox.txt > firefox_count.txt

