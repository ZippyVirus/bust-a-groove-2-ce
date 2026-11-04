"""Append Hamm's assets to the regenerated Frida archive; preserve every old row."""
import struct,json,math
from pathlib import Path
import hamm_assets as h
import hamm_stage
import build_frida_xa as xa

def main():
    h.OUT.mkdir(parents=True,exist_ok=True)
    path=h.ROOT/'BAG2_build/generated/frida_model/BUST2.BIN'
    b=bytearray(path.read_bytes());retail=h.f.kids(h.f.BAG2_BIN.read_bytes())
    assert all(retail[a]==retail[b] for a,b in h.ALIASES.items())
    assert all(retail[i]==retail[33] for i in range(46,51))
    new=h.character_entries();new['stage']=hamm_stage.build()[0]
    for key,data in new.items():
        end=(len(b)+2047)&~2047;b+=bytes(end-len(b))
        struct.pack_into('<II',b,8+8*h.ENTRIES[key],end,len(data));b+=data
    b+=bytes((-len(b))%2048);path.write_bytes(b)
    # Channel 3 in file 4 is a filler Fever copy; ordinary CE requests track 28
    # for Fever. Its old stage+16 path requires a flag the current game clears.
    # Hamm's song is the Japanese release's version (Bust A Move, SLPS_012.32):
    # DANCEXA1 channel 3, 2185 sectors; its chart (first beat 520, 6266 frames)
    # is the Hamm - Stage chart edit, see notes/HAMM_PORT.md.
    dest=h.ROOT/'BAG2_build/generated/frida_model/BUST2_04.XA'
    data=bytearray(dest.read_bytes());src=(h.BAG1_JPN/'XA/DANCEXA1.XA').read_bytes()
    channel=3;sectors=[src[i:i+2336] for i in range(0,len(src),2336)
                       if src[i+1]==3 and src[i+2]&4]
    from song_loudness import apply as level_hamm_song
    sectors=level_hamm_song(sectors)
    positions=list(range(channel,len(data)//2336,8));assert len(sectors)<=len(positions)
    filler=next(data[i*2336:(i+1)*2336] for i in positions if not data[i*2336+2]&4)
    for k,pos in enumerate(positions):
        sector=bytearray(sectors[k] if k<len(sectors) else filler)
        sector[1]=sector[5]=channel;struct.pack_into('<I',sector,2332,xa.edc(sector[:2332]))
        data[pos*2336:(pos+1)*2336]=sector
    dest.write_bytes(data)
    (h.OUT/'assets.json').write_text(json.dumps(dict(entries=h.ENTRIES,sizes={k:len(v) for k,v in new.items()},
        xa=dict(level_asset='tools/audio_assets/hamm_level.adpcm',source='BAG1 JPN DANCEXA1.XA channel 3',track=27,channel=3,sectors=len(sectors),seconds=len(sectors)/18.75,
                table_length=math.ceil(len(sectors)/18.75))),indent=2)+'\n')
    print('Hamm assets appended, originals unchanged')

if __name__=='__main__':main()
