local sp = manager.machine.devices[':maincpu'].spaces['program']
local f = assert(io.open('C:/Bust a Groove 2 CE/notes/arcade_debug_20261028/ram.bin', 'wb'))
f:write(sp:read_range(0, 0x3fffff, 8))
f:close()
print('Arcade research RAM dumped')
