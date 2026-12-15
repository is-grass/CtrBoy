#!/bin/bash
set -e

make
bannertool makebanner -i meta/banner.png -a meta/audio.wav -o banner.bin
bannertool makesmdh -i meta/icon.png -s "CtrBoy" -l "CtrBoy a GB/GBC emulator for 3DS" -p "is-grass" -o icon.bin
makerom -f cia -o CtrBoy.cia -rsf meta/app.rsf -target t -exefslogo -elf CtrBoy.elf -icon icon.bin -banner banner.bin

echo "Build succeded!"