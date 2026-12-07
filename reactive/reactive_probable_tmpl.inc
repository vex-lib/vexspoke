// reactive/reactive_probable_tmpl.inc, the ReactiveProbable DEFINITION template.
//
// TEMPLATE, NOT A SOURCE: included once per instantiation's own `.c`. The caller
// defines VEX_NAME, VEX_T, VEX_TYPE_ID, VEX_TO_WORD, VEX_FROM_WORD, VEX_ZERO,
// and VEX_VALUE_OF (formats the value for the engine's valueOf).
//
// get() is the roll: with probability `chance` it yields the held value, else the
// empty value. _set publishes a new value+chance (atomic, never fires, the owner
// drains, same engine contract). The typed channels are the shared trampolines.

// The typed stringifier: bound to the engine so Reactive_valueOf finds it.
static fn VEX_CAT(VEX_NAME, _valueOf)(pointer word, utf8 *out, bytes cap) {
    VEX_T value = VEX_FROM_WORD(word);
    VEX_VALUE_OF(out, cap, value);
}

VEX_NAME *VEX_CAT(VEX_NAME, _2)(VEX_T value, f32 chance) {
    VEX_NAME *self = (VEX_NAME*) Memory_alloc(VEX_TYPE_ID, Vexspoke_arena(), sizeof(VEX_NAME));
    if (self == nullptr)
        return nullptr;
    Reactive_init(&(*self).base, VEX_TO_WORD(value));
    Reactive_setValueOf(&(*self).base, VEX_CAT(VEX_NAME, _valueOf));
    (*self).chance = chance;
    return self;
}

VEX_NAME *VEX_CAT(VEX_NAME, _0)() {
    return VEX_CAT(VEX_NAME, _2)(VEX_ZERO, 0.0f);
}

fn VEX_CAT(VEX_NAME, _free)(VEX_NAME *self) {
    if (self == nullptr)
        return;
    Reactive_shutdown(&(*self).base);
    Memory_freeRaw(self);
}

fn VEX_CAT(VEX_NAME, _set)(VEX_NAME *self, VEX_T value, f32 chance) {
    if (self == nullptr)
        return;
    (*self).chance = chance;
    Reactive_store(&(*self).base, VEX_TO_WORD(value));
}

f32 VEX_CAT(VEX_NAME, _getChance)(readonly VEX_NAME *self) {
    return self ? (*self).chance : 0.0f;
}

VEX_T VEX_CAT(VEX_NAME, _get)(readonly VEX_NAME *self) {
    if (self == nullptr)
        return VEX_ZERO;
    // The one-fire read delivers the held value, then the roll decides whether
    // this read is a hit (the value) or a miss (the empty value).
    VEX_T held = VEX_FROM_WORD(Reactive_load((Reactive*) &(*self).base));
    d64 roll = Random_nextf64(Random_system());
    if (roll < (d64) (*self).chance)
        return held;
    return VEX_ZERO;
}

VEX_CHANNELS_DEF(VEX_NAME, VEX_FROM_WORD);
