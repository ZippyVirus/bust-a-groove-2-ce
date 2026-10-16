#!/bin/sh
# dis.sh <raw.bin> <base hex> [start] [stop]
in=$1; base=$2; s=$3; e=$4
llvm-objcopy -I binary -O elf32-tradlittlemips --rename-section .data=.text,alloc,load,code,contents $in /tmp/dis_$$.elf
llvm-objdump --triple=mipsel -d --no-show-raw-insn --adjust-vma=$base --start-address=$(printf '0x%x' $((s-base))) --stop-address=$(printf '0x%x' $((e-base))) /tmp/dis_$$.elf | sed 1,6d | sed -E "s/ <[^>]*>//"
rm -f /tmp/dis_$$.elf
