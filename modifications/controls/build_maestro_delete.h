#pragma once
#include "build_maestro.h"
// One confirmation for a single saved-slot identity. No flash/write on the
// key thread. A second event is eligible only after a prompt has been shown.
struct MaestroDelete {
    u32 slot, at, visible, status, status_at;
};
enum { MAESTRO_DELETE_ARM=1, MAESTRO_DELETE_CONFIRM=2, MAESTRO_DELETE_BLOCKED=3,
       MAESTRO_DELETE_FAILED=4, MAESTRO_DELETE_DONE=5, MAESTRO_DELETE_MS=3000 };
static inline void maestro_delete_cancel(MaestroDelete* d) {
    d->slot=0; d->visible=0; d->status=0;
}
static inline void maestro_delete_status(MaestroDelete* d,u32 status,u32 ms) {
    d->slot=0; d->visible=0; d->status=status; d->status_at=ms;
}
static inline void maestro_delete_poll(MaestroDelete* d,u32 slot,u32 ms,bool allowed) {
    if(!allowed || (d->slot && (d->slot!=slot || ms-d->at>=MAESTRO_DELETE_MS))) maestro_delete_cancel(d);
    else if(d->status && ms-d->status_at>=MAESTRO_DELETE_MS) d->status=0;
}
static inline u32 maestro_delete_click(MaestroDelete* d,u32 slot,u32 ms,bool allowed,bool loaded) {
    maestro_delete_poll(d,slot,ms,allowed);
    if(!allowed || !slot || slot>64) return 0;
    if(loaded) { maestro_delete_status(d,MAESTRO_DELETE_BLOCKED,ms); return 0; }
    if(d->slot==slot) {
        if(!d->visible) return 0;
        maestro_delete_cancel(d); return MAESTRO_DELETE_CONFIRM;
    }
    d->slot=slot; d->at=ms; d->visible=0; d->status=0;
    return MAESTRO_DELETE_ARM;
}
static inline const char* maestro_delete_prompt(const MaestroDelete* d,u32 ms) {
    if(d->slot) return ((ms-d->at)/300u)%2u ? "" : "delete ?";
    if(d->status==MAESTRO_DELETE_BLOCKED) return "load other set";
    if(d->status==MAESTRO_DELETE_FAILED) return "not deleted";
    if(d->status==MAESTRO_DELETE_DONE) return "deleted";
    return "";
}
