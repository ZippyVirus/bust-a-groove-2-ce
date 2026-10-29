local root = 'C:/Bust a Groove 2 CE/notes/arcade_debug_20261028/'
local page = tonumber(os.getenv('BAM_RESEARCH_PAGE') or '0')
local ports = manager.machine.ioport.ports
ports[':DSW'].fields['Service Mode'].user_value = 0
local down = ports[':P2']:field(0x40)
local enter = ports[':SYSTEM']:field(1)
local frame = 0
emu.register_frame_done(function()
  frame = frame + 1
  for i=1,page do
    if frame == 240+i*20 then down:set_value(1) end
    if frame == 246+i*20 then down:set_value(0) end
  end
  if frame == 260+page*20 then enter:set_value(1) end
  if frame == 266+page*20 then enter:set_value(0) end
  if frame == 360+page*20 then
    manager.machine.screens[':screen']:snapshot(root .. 'page_' .. page .. '.png')
  end
end)
