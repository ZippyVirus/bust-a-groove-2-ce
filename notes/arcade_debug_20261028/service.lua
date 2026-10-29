local root = 'C:/Bust a Groove 2 CE/notes/arcade_debug_20261028/'
manager.machine.ioport.ports[':DSW'].fields['Service Mode'].user_value = 0
for tag, port in pairs(manager.machine.ioport.ports) do
  for name, field in pairs(port.fields) do
    print(tag, name, field.name, field.mask, field.defvalue)
    if tag == ':SERVICE' and name == 'Service Mode' then field:set_value(1) end
  end
end
local frame = 0
emu.register_frame_done(function()
  frame = frame + 1
  if frame == 240 then
    manager.machine.screens[':screen']:snapshot(root .. 'service.png')
    local f = assert(io.open(root .. 'service_ram.bin', 'wb'))
    f:write(manager.machine.devices[':maincpu'].spaces['program']:read_range(0, 0x3fffff, 8))
    f:close()
  end
end)
