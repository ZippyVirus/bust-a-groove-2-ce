-- Exploratory driver for MAME bam2 (arcade songs D1, 2026-11-18). Schedule from BAM_SCRIPT: "frame:port:mask:dur;..."
-- Snapshots every BAM_SNAP frames into BAM_OUT.
local out = os.getenv('BAM_OUT')
local every = tonumber(os.getenv('BAM_SNAP') or '300')
local plan = {}
for f, tag, mask, dur in string.gmatch(os.getenv('BAM_SCRIPT') or '', '(%d+):([^:]+):(%d+):(%d+)') do
  table.insert(plan, {tonumber(f), tag, tonumber(mask), tonumber(dur)})
end
local ports = manager.machine.ioport.ports
if os.getenv('BAM_LIST') then
  for tag, port in pairs(ports) do for name, field in pairs(port.fields) do print(tag, name, field.mask) end end
end
if os.getenv('BAM_REGION') then local f = ports[':DSW'].fields['Region']; for k,v in pairs(f.settings) do print('region setting', k, v) end; f.user_value = tonumber(os.getenv('BAM_REGION')) end
local frame, held = 0, {}
emu.register_frame_done(function()
  frame = frame + 1
  for _, p in ipairs(plan) do
    local field = ports[':' .. p[2]] and ports[':' .. p[2]]:field(p[3])
    if field then
      if frame == p[1] then field:set_value(1) end
      if frame == p[1] + p[4] then field:set_value(0) end
    end
  end
  if frame % every == 0 then manager.machine.screens[':screen']:snapshot(string.format('%s/f%06d.png', out, frame)) end
end)


