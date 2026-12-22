#!/bin/sh
cd "$(dirname "$0")" || exit 1
alive=0
awake=0
cleanup(){
 if [ "$awake" = 1 ]; then rm -f /tmp/stay_awake; fi
 if [ "$alive" = 1 ]; then rm -f /tmp/stay_alive; fi
 sync
}
trap cleanup EXIT
if [ ! -e /tmp/stay_alive ] && echo 1 >/tmp/stay_alive; then alive=1; fi
if [ ! -e /tmp/stay_awake ] && echo 1 >/tmp/stay_awake; then awake=1; fi
./rescue >/tmp/rose_alhamra.log 2>&1
