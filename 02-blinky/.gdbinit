target extended-remote :3333
monitor reset halt
load
set print pretty on
set disassemble-next-line on
break main
