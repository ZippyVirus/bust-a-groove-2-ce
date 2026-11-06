/* Original Scene_LoadStep node-sprite construction around80034770..800348CC.
 * Analysis excerpt, not a native entry and not an enabled replacement.
 * Native instructions populate these fields, then link a draw-mode packet and
 * SPRT into ordering-table slot0. CE only relocates/extends the rectangle table
 * and supplies its icon indices. Original map sheet virtual V origin is200.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef struct { u8 u,v,w,h; } MapRect;
typedef struct { s16 x,y; } MapPosition;
typedef struct { u8 r,g,b,code;s16 x,y;u8 u,v;u16 clut;u16 w,h; } SpriteBody;

/* Signature introduced for this readable excerpt. `shade` is native128, or96
 * on the blinking current route node. Caller resolves the native/CE icon id.
 * The record's height is read through a separate table+3 pointer in the native
 * loop, which must remain synchronized with the table base when it relocates.
 */
void LoadingMap_NodeSprite_Excerpt(SpriteBody *p,const MapRect *rect,
                                 MapPosition position,u8 base_u,u8 base_v,
                                 u16 clut,u8 shade)
{
    p->r=p->g=p->b=shade;
    p->code=0x66;                     /* native semi-transparent SPRT */
    p->x=position.x;p->y=position.y;
    p->u=base_u+rect->u;p->v=base_v+rect->v;
    p->clut=clut;p->w=rect->w;p->h=rect->h;
    /* Native SetDrawTPage uses the map sheet's tpage|0x20. Transparent CLUT
     * entries remain zero; outer shadow texels were nonzero gray bitmap data,
     * rather than an oversized native height or an opaque-zero palette entry.
     */
}
