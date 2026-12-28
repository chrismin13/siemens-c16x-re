"""Changes to the ECU program O758301C, each switched by its own byte in unused calibration space.

A blank (0xFF) or zero switch leaves the stock behaviour, so the changed program runs every existing calibration like the stock program does,
and tuning stays a calibration job: the program is flashed once. Design and results: README.md.
"""
from dataclasses import dataclass, field

CODE = 0xE0D00                 # free flash 0xE0C98-0xE7FFF, inside the program CRC
CAL = 0x77CB0                  # free calibration 0x77CAF-0x77FFF, inside the calibration CRC; DPP1 addresses it as 0x7CB0
PAGE, OFFSET = CAL >> 14, CAL & 0x3FFF
RAM, RAM_END = 0xD780, 0xD7C0  # unused RAM: nothing in the program refers to 0xD77E-0xD7FF. Cleared once at start-up by RAM_CLEAR

FW = {                         # routines and variables of the stock program (ecu/simtec75/re/symbols)
    "axis_a_u8": 0xA3002, "split1d_u8": 0xA3168, "mul_shr_sat": 0xA4D2E, "sub_sat_u16": 0xA4EB2, "add_sat_u16": 0xA42E6,
    "hooked_call": 0xD0000, "fuel_pump_on": 0xD4E32, "v_pump_prime_tmr": 0xF674,
    "v_rpm32": 0xCADA, "v_eng_flags": 0xFDBE, "v_air_flow_sp": 0xD760, "v_air_flow_cyl": 0xD6E8,
    "fan_output": 0xB663C, "v_fan_stage": 0xC805, "v_cru_tap_count": 0xC7DE, "v_cru_press_tmr": 0xC7E1, "v_cru_cmd_raw": 0xC7DC, "c_cru_hold_time": 0x0316, "v_ect": 0xCB55, "v_can_tx_ptr": 0xD12E, "v_can300_b7": 0xC768, "v_can510_ect": 0xC76A,
    "idle_pd_ctrl": 0xBB648, "tq_antistall_floor": 0xD0A98, "v_tq_ctrl_flags": 0xFD6C, "v_idle_target": 0xE16A, "v_rpm": 0xE15A, "v_idle_grad_f": 0xC937,
    "v_idle_tq_p": 0xD3B4, "v_idle_tq_spark": 0xD3B6, "v_idle_tq_i": 0xD3B8, "v_tq_min": 0xE4D6, "v_antistall_div": 0xCB78, "mdl": 0xFE0E, "mdh": 0xFE0C,
    "v_clutch_flags": 0xFD40, "v_key_flags": 0xFD30, "v_starter_flags": 0xFD66, "v_flt_stored": 0xFD9E, "v_start_lockout": 0xCB3F, "v_crank_tmr": 0xE44E, "v_crank_reset": 0xCB42,
    "can_obj11": 0xEFB0, "can_obj12": 0xEFC0,                  # message objects of the OBD CAN controller that the program never uses
    # own variables in RAM
    "fl_stage": RAM, "fl_wait": RAM + 1, "oh_hot": RAM + 2, "oh_wait": RAM + 4, "oh_next": RAM + 6,
    "ls_i": RAM + 8, "ls_add": RAM + 10, "ls_floor_raw": RAM + 12, "ls_pd": RAM + 14, "ct_held": RAM + 16,
}


@dataclass(frozen=True)
class Item:
    name: str
    at: int                    # offset in the calibration block
    kind: str                  # b, w, axis (length byte first), bytes, words
    off: object                # value that means "stock"
    comment: str = ""

    @property
    def address(self):
        return CAL + self.at

    def encode(self, v):
        if self.kind == "b":
            return bytes([v])
        if self.kind == "w":
            return v.to_bytes(2, "little")
        if self.kind == "words":
            if any(x & 1 for x in v):
                raise ValueError(f"{self.name}: a word at an odd address makes the CPU trap")
            return b"".join(x.to_bytes(2, "little") for x in v)
        return bytes([len(v), *v]) if self.kind == "axis" else bytes(v)


@dataclass(frozen=True)
class Patch:
    name: str
    hooks: tuple               # (address of the replaced instruction, its four bytes, label it now calls)
    source: str
    items: tuple = field(default_factory=tuple)


AIR_LEAD = Patch(
    "air_lead", ((0xC588A, "f2fc60d7", "air_lead"),),           # 0c577a: mov r12,[v_air_flow_sp] before the throttle area is worked out
    items=(
        Item("al_on", 0x00, "b", 0xFF, "1 = on"),
        Item("al_cap", 0x02, "w", 0, "most flow it may add or take away, counts of D760"),
        Item("al_rpm", 0x04, "axis", None, "rpm / 32, 8 points"),
        Item("al_up", 0x0E, "bytes", None, "gain while more air is wanted, 32 = 1.0"),
        Item("al_dn", 0x16, "bytes", None, "gain while less air is wanted, 32 = 1.0"),
    ),
    source="""
; Returns in r12 the flow the throttle is opened for: wanted + gain(rpm) * (wanted - what the cylinders get now), limited to +-al_cap.
; Everything ends by itself when the wanted flow is reached. Idle (FDBE.2), start (.1) and stopped engine (.0) keep the stock behaviour.
air_lead:
    mov   r12,[v_air_flow_sp]
    movb  rl4,[al_on]
    cmpb  rl4,#1
    jmp   ne,done
    jb    v_eng_flags.0,done
    jb    v_eng_flags.1,done
    jb    v_eng_flags.2,done
    push  r8
    push  r9
    mov   r9,[v_air_flow_cyl]       ; read once: the segment task can change it at any moment
    mov   r12,#al_rpm_ofs
    mov   r13,#page
    movbz r14,[v_rpm32]
    calls axis_a_u8
    mov   r8,[v_air_flow_sp]
    cmp   r8,r9
    jmp   c,falling
    sub   r8,r9
    mov   r12,#al_up_ofs
    calls scaled
    mov   r13,r4
    mov   r12,[v_air_flow_sp]
    calls add_sat_u16
    jmp   uc,out
falling:
    sub   r9,r8
    mov   r8,r9
    mov   r12,#al_dn_ofs
    calls scaled
    mov   r13,r4
    mov   r12,[v_air_flow_sp]
    calls sub_sat_u16
out:
    mov   r12,r4
    pop   r9
    pop   r8
done:
    rets
scaled:                             ; r4 = min(al_cap, r8 * table(r12) / 32)
    mov   r13,#page
    calls split1d_u8
    movbz r13,rl4
    mov   r12,r8
    mov   r14,#5
    calls mul_shr_sat
    cmp   r4,[al_cap]
    jmp   ule,scaled_ok
    mov   r4,[al_cap]
scaled_ok:
    rets
""")

PUMP_PRIME = Patch(
    "pump_prime", ((0xDFCB6, "da0d0000", "pump_prime"),),       # 0dfc92 (ignition back on during the after-run): its last call, 0d0000
    items=(Item("pp_on", 0x20, "b", 0xFF, "1 = prime the fuel pump at every ignition on"),),
    source="""
; What sys_app_init (0dcf9c) does after an ECU start. The timer's own callback 0d4e5c still stops the pump after 3 s with the engine stopped.
pump_prime:
    calls hooked_call
    movb  rl4,[pp_on]
    cmpb  rl4,#1
    jmp   ne,prime_done
    mov   r12,#3
    mov   [v_pump_prime_tmr],r12
    calls fuel_pump_on
prime_done:
    rets
""")

RAM_CLEAR = Patch(
    "ram_clear", ((0xDCD78, "f78ed4cb", "ram_clear"),),         # sys_app_init, runs once before the scheduler starts: movb [0cbd4],zeros
    source=f"""
ram_clear:
    movb  [0xcbd4],zeros
    mov   r12,#{RAM}
    mov   r4,#0
clear_next:
    mov   [r12],r4
    add   r12,#2
    cmp   r12,#{RAM_END}
    jmp   ne,clear_next
    rets
""")

CRUISE_SNAP = Patch(
    "cruise_snap", ((0xB44DE, "da0ae642", "cruise_up"), (0xB4520, "da0ab24e", "cruise_down"),      # cru_command_apply 0b440e, clicks only: target +- clicks * step
                    (0xB4BAC, "f7f2dcc7", "cruise_held"), (0xB4BB4, "f7f2dcc7", "cruise_held")),      # 0b4600, both buttons, every 10 ms while held: command 6 (faster) or 8 (slower)
    items=(
        Item("cs_on", 0x21, "b", 0xFF, "1 = a click goes to the next multiple"),
        Item("cs_grid", 0x22, "w", 0, "km/h x 128"),
        Item("cs_near", 0x24, "w", 0, "closer than this to a multiple counts as being on it, km/h x 128"),
        Item("ch_on", 0x58, "b", 0xFF, "1 = holding a button jumps to the next multiple, again and again"),
        Item("ch_rep", 0x59, "b", 0, "time between two jumps, 10 ms"),
    ),
    source="""
; r12 = target speed, r13 = clicks * step, result in r4. SET does not come here. The limits and the refusal of far targets follow as before.
; A jump of a held button arrives as 64 clicks (or -64), which no finger can do within the 100 ms between two calls.
cruise_up:
    movbz r5,[v_cru_tap_count]
    cmp   r5,#32
    jmp   nc,up_jump
    movb  rl4,[cs_on]
    cmpb  rl4,#1
    jmp   eq,up_snap
    calls add_sat_u16
    rets
up_jump:
    mov   r5,#1
up_snap:
    add   r12,[cs_near]
    mov   [mdl],r12
    mov   r12,[cs_grid]
    divu  r12
    mov   r4,[mdl]                  ; multiples below or at the target
    add   r4,r5
    mulu  r4,r12
    mov   r4,[mdh]
    cmp   r4,#0
    jmp   ne,up_far
    mov   r4,[mdl]
    rets
up_far:
    mov   r4,#0xffff
    rets
cruise_down:
    movbz r5,[v_cru_tap_count]      ; negative
    neg   r5
    and   r5,#0xff
    cmp   r5,#32
    jmp   nc,down_jump
    movb  rl4,[cs_on]
    cmpb  rl4,#1
    jmp   eq,down_snap
    calls sub_sat_u16
    rets
down_jump:
    mov   r5,#1
down_snap:
    sub   r12,[cs_near]
    add   r12,[cs_grid]
    sub   r12,#1
    mov   [mdl],r12
    mov   r12,[cs_grid]
    divu  r12
    mov   r4,[mdl]                  ; multiples up to the first one at or above the target
    cmp   r4,r5
    jmp   ule,down_zero
    sub   r4,r5
    mulu  r4,r12
    mov   r4,[mdl]
    rets
down_zero:
    mov   r4,#0
    rets

cruise_held:                        ; rl1 = 6 or 8. The press timer stands still at c_cru_hold_time + 1 in this state, so it can time the jumps
    movb  rl4,[ch_on]
    cmpb  rl4,#1
    jmp   eq,held_on
    movb  [v_cru_cmd_raw],rl1
    rets
held_on:
    movbz r12,[v_cru_press_tmr]
    movbz r13,[c_cru_hold_time]
    add   r13,#1
    cmp   r12,r13
    jmp   ne,held_wait
    mov   r4,#3                     ; the command and count of clicks
    mov   r5,#64
    cmpb  rl1,#8
    jmp   ne,held_send
    mov   r4,#4
    mov   r5,#0xc0
held_send:
    movb  [v_cru_tap_count],rl5
    movb  [v_cru_cmd_raw],rl4
    jmp   uc,held_count
held_wait:
    movb  [v_cru_cmd_raw],zeros
held_count:
    movbz r5,[ch_rep]
    add   r5,r13
    add   r12,#1
    cmp   r12,r5
    jmp   c,held_store
    mov   r12,r13
held_store:
    mov   r4,r12
    movb  [v_cru_press_tmr],rl4
    rets
""")

CLUTCH_START = Patch(
    "clutch_start", ((0xCE35E, "f3f242cb", "start_count"), (0xCE4AE, "f3f23fcb", "start_allowed"), (0xCE43A, "f2fc4ee4", "start_goes_on")),      # starter task 0ce35c, 10 ms
    items=(
        Item("ct_on", 0x5A, "b", 0xFF, "1 = the starter needs the clutch pedal"),
        Item("ct_hold", 0x5C, "w", 0, "key held this long starts without it, 10 ms"),
    ),
    source="""
; FD30.14 = key in the start position, FD66.5 = starter on, FD40.7 = clutch switch pressed (debounced), FD9E.10 = P0704 clutch switch stored.
start_count:                        ; every pass: how long the key is held without the starter running
    jnb   v_key_flags.14,count_clear
    jb    v_starter_flags.5,count_clear
    mov   r4,[ct_held]
    add   r4,#1
    jmp   eq,count_done             ; stays at the top
    mov   [ct_held],r4
    jmp   uc,count_done
count_clear:
    mov   [ct_held],zeros
count_done:
    movb  rl1,[v_crank_reset]       ; the replaced instruction, a conditional jump follows
    rets

start_allowed:                      ; key held, ignition on, engine stopped. rl1 = 0 lets the starter begin
    movb  rl1,[v_start_lockout]
    jmp   ne,allowed_done
    movb  rl4,[ct_on]
    cmpb  rl4,#1
    jmp   ne,allowed_yes
    jb    v_clutch_flags.7,allowed_yes
    jb    v_flt_stored.10,allowed_yes
    mov   r4,[ct_held]
    cmp   r4,[ct_hold]
    jmp   nc,allowed_yes
    movb  rl1,#1
    cmpb  rl1,#0
    rets
allowed_yes:
    movb  rl1,#0
    cmpb  rl1,#0
allowed_done:
    rets

start_goes_on:                      ; starter running, key let go: r12 = crank time, compared with the time it may go on (0x7075A)
    mov   r12,[v_crank_tmr]
    movb  rl4,[ct_on]
    cmpb  rl4,#1
    jmp   ne,goes_on_done
    jb    v_clutch_flags.7,goes_on_done
    mov   r12,#0xffff               ; clutch up: stop now
goes_on_done:
    rets
""")

FAN_LEAD = Patch(
    "fan_lead", ((0xB65A8, "da0b3c66", "fan_step"), (0xB6744, "f3fc05c8", "fan_relay_b"), (0xB674E, "c2fc05c8", "fan_relay_w")),
    items=(Item("fl_dly", 0x26, "b", 0xFF, "relay this many 100 ms passes after the torque; 0 or 0xFF = together"),),
    source="""
; The fan stage 0xC805 changes as before and with it the torque for the fan (tq_fan_load). Only the relays follow a rising stage later.
fan_step:                           ; in place of the only call of cool_fan_output, every 100 ms
    calls fan_output                ; the relays use fl_stage of the pass before
    movb  rl4,[v_fan_stage]
    movb  rl5,[fl_dly]
    cmpb  rl5,#0xff
    jmp   eq,fan_same
    cmpb  rl5,#0
    jmp   eq,fan_same
    movbz r12,[fl_stage]
    movbz r13,rl4
    cmp   r13,r12
    jmp   ule,fan_same              ; stage unchanged or lower: at once
    movbz r12,[fl_wait]
    add   r12,#1
    movbz r13,rl5
    cmp   r12,r13
    jmp   nc,fan_same
    mov   r4,r12
    movb  [fl_wait],rl4
    rets
fan_same:
    movb  [fl_stage],rl4
    movb  [fl_wait],zeros
    rets
fan_relay_b:                        ; rl6 = stage for the relays, zero flag as after the replaced movb
    movb  rl6,[fl_dly]
    cmpb  rl6,#0xff
    jmp   eq,fan_b_stock
    cmpb  rl6,#0
    jmp   eq,fan_b_stock
    movb  rl6,[fl_stage]
    rets
fan_b_stock:
    movb  rl6,[v_fan_stage]
    rets
fan_relay_w:                        ; r12
    movb  rl6,[fl_dly]
    cmpb  rl6,#0xff
    jmp   eq,fan_w_stock
    cmpb  rl6,#0
    jmp   eq,fan_w_stock
    movbz r12,[fl_stage]
    rets
fan_w_stock:
    movbz r12,[v_fan_stage]
    rets
""")

HEAT_AND_LOG = Patch(
    "heat_and_log", ((0xB0080, "f6fc2ed1", "can_extra"), (0xB0798, "f3f268c7", "lamp_byte"), (0xB087E, "f3f46ac7", "gauge_byte")),
    items=(
        Item("oh_on", 0x27, "b", 0xFF, "1 = warn when the coolant is too hot"),
        Item("oh_hi", 0x28, "b", 0xFF, "warn from here, raw * 0.75 - 48 C"),
        Item("oh_lo", 0x29, "b", 0, "stop below here"),
        Item("oh_deb", 0x2A, "w", 0, "hot for this long first, 10 ms"),
        Item("oh_every", 0x2C, "w", 0, "between two chimes, 10 ms"),
        Item("oh_id", 0x2E, "w", 0, "CAN id of the chime request to the steering column module"),
        Item("oh_chime", 0x30, "bytes", None, "priority, sound, period, repeats, duty"),
        Item("oh_lamp", 0x35, "b", 0xFF, "1 = flash the engine lamp meanwhile"),
        Item("oh_gauge", 0x36, "b", 0xFF, "degrees added to the coolant value sent to the cluster meanwhile; 0xFF = none"),
        Item("tl_on", 0x37, "b", 0xFF, "1 = first log frame, 2 = both, every 10 ms"),
        Item("tl_id", 0x38, "w", 0, "CAN id of the first log frame, the second is one higher"),
        Item("tl_a", 0x3A, "words", None, "four RAM words of the first frame, even addresses"),
        Item("tl_b", 0x42, "words", None, "four RAM words of the second, even addresses"),
    ),
    source="""
; Every 10 ms, only while the ECU is allowed to send on the OBD CAN. Uses message objects 11 and 12, which the stock program leaves invalid.
can_extra:
    mov   [v_can_tx_ptr],r12        ; the replaced instruction
    push  r8
    push  r9
    calls heat_check
    movb  rl4,[tl_on]
    cmpb  rl4,#1
    jmp   eq,log_a
    cmpb  rl4,#2
    jmp   ne,extra_done
    mov   r8,#can_obj12
    mov   r9,#tl_b
    mov   r12,[tl_id]
    add   r12,#1
    calls send_words
log_a:
    mov   r8,#can_obj11
    mov   r9,#tl_a
    mov   r12,[tl_id]
    calls send_words
extra_done:
    pop   r9
    pop   r8
    rets

open_object:                        ; r8 = object, r12 = id, r13 = length: carry set if it is still sending
    mov   r4,[r8]
    and   r4,#0x2000
    jmp   ne,obj_busy
    mov   r4,#0x5555
    mov   [r8],r4                   ; invalid while it is written
    mov   r5,r8
    add   r5,#2
    mov   r4,r12
    shl   r4,#13
    shr   r12,#3
    or    r4,r12
    mov   [r5],r4                   ; id
    add   r5,#2
    mov   r4,#0
    mov   [r5],r4
    add   r5,#2
    shl   r13,#4
    or    r13,#8                    ; transmit
    mov   r4,r13
    movb  [r5],rl4
    add   r5,#1                     ; r5 = first data byte
    cmp   r4,#0
    rets
obj_busy:
    mov   r4,#0
    cmp   r4,#1
    rets

send_words:                         ; r8 = object, r9 = list of four addresses, r12 = id
    mov   r13,#8
    calls open_object
    jmp   c,words_done
    mov   r13,#4
word_next:
    mov   r12,[r9]
    and   r12,#0xfffe               ; a word read at an odd address would restart the ECU
    mov   r4,[r12]
    movb  [r5],rl4
    add   r5,#1
    movb  [r5],rh4
    add   r5,#1
    add   r9,#2
    sub   r13,#1
    jmp   ne,word_next
    mov   r4,#0x6695
    mov   [r8],r4                   ; valid, new data, send
words_done:
    rets

heat_check:
    movb  rl4,[oh_on]
    cmpb  rl4,#1
    jmp   ne,heat_off
    jb    v_eng_flags.0,heat_off    ; engine not running: heat soak after a stop is normal
    jb    v_eng_flags.1,heat_off
    movbz r4,[v_ect]
    movbz r12,[oh_hot]
    cmp   r12,#0
    jmp   ne,is_hot
    movbz r5,[oh_hi]
    cmp   r4,r5
    jmp   c,heat_off
    mov   r12,[oh_wait]
    add   r12,#1
    mov   [oh_wait],r12
    cmp   r12,[oh_deb]
    jmp   c,heat_done
    movb  rl4,#1
    movb  [oh_hot],rl4
    mov   [oh_next],zeros
is_hot:
    movbz r4,[v_ect]
    movbz r5,[oh_lo]
    cmp   r4,r5
    jmp   c,heat_off
    mov   r12,[oh_next]
    cmp   r12,#0
    jmp   eq,chime
    sub   r12,#1
    mov   [oh_next],r12
    rets
chime:
    mov   r8,#can_obj11
    mov   r12,[oh_id]
    mov   r13,#5
    calls open_object
    jmp   c,heat_done               ; busy: next time
    mov   r9,#oh_chime
    mov   r13,#5
chime_next:
    movb  rl4,[r9]
    movb  [r5],rl4
    add   r5,#1
    add   r9,#1
    sub   r13,#1
    jmp   ne,chime_next
    mov   r4,#0x6695
    mov   [r8],r4
    mov   r12,[oh_every]
    mov   [oh_next],r12
heat_done:
    rets
heat_off:
    movb  [oh_hot],zeros
    mov   [oh_wait],zeros
    rets

lamp_byte:                          ; rl1 = byte 7 of CAN 0x300: bits 1:0 = 01 lamp off, 00 on, 10 flashing
    movb  rl1,[v_can300_b7]
    movb  rl4,[oh_lamp]
    cmpb  rl4,#1
    jmp   ne,lamp_done
    movb  rl4,[oh_hot]
    cmpb  rl4,#1
    jmp   ne,lamp_done
    movbz r4,rl1
    and   r4,#0xfc
    or    r4,#2
    movb  rl1,rl4
lamp_done:
    rets
gauge_byte:                         ; rl2 = coolant in CAN 0x510, C + 40
    movb  rl2,[v_can510_ect]
    movb  rl4,[oh_gauge]
    cmpb  rl4,#0xff
    jmp   eq,gauge_done
    movb  rl5,[oh_hot]
    cmpb  rl5,#1
    jmp   ne,gauge_done
    movbz r4,rl4
    movbz r5,rl2
    add   r4,r5
    cmp   r4,#0xfe
    jmp   ule,gauge_set
    mov   r4,#0xfe
gauge_set:
    movb  rl2,rl4
gauge_done:
    rets
""")

IDLE_SUPPORT = Patch(
    "idle_support", ((0xCE7DA, "da0b48b6", "support_pd"), (0xCE782, "da0d980a", "support_floor")),     # the calls of idle_pd_ctrl and tq_antistall_floor
    items=(
        Item("ls_on", 0x4A, "b", 0xFF, "1 = hold the idle speed with a foot on the gas too"),
        Item("ls_up", 0x4B, "b", 0, "slow part: rise per 10 ms, 1/8192 Nm per rpm below the idle speed"),
        Item("ls_dn", 0x4C, "b", 0, "slow part: fall, per rpm above idle speed + ls_band"),
        Item("ls_kp", 0x4D, "b", 0, "quick part, 1/256 Nm per rpm below the idle speed"),
        Item("ls_kd", 0x4E, "b", 0, "quick part while the revs fall, 1/32 Nm per 32 rpm/s"),
        Item("ls_band", 0x50, "w", 0, "rpm above the idle speed up to which the slow part is kept and falling revs count"),
        Item("ls_imax", 0x52, "w", 0, "most slow torque, 1/32 Nm"),
        Item("ls_pdmax", 0x54, "w", 0, "most quick torque, 1/32 Nm"),
        Item("ls_fade", 0x56, "w", 0, "slow part handed back to idle control, 1/32 Nm per 10 ms"),
    ),
    source="""
; Stock idle control is switched off by any touch of the pedal. This keeps a part of it: torque is only ever added, only below about the idle speed.
; All of it goes into the least torque 0xE4D6 (the bottom of the pedal's range, where stock anti-stall and idle control's I already work), because
; Level 2 allows no idle P or D at all while idle control is off (0a7b3e), but up to 50 Nm on the least torque over its own estimate (0x73A88).
support_pd:
    calls idle_pd_ctrl
    movb  rl4,[ls_on]
    cmpb  rl4,#1
    jmp   eq,sup_active
    rets
sup_active:
    jb    v_tq_ctrl_flags.14,sup_reset      ; idle control forbidden
    jb    v_eng_flags.0,sup_reset
    jb    v_eng_flags.1,sup_reset
    jb    v_eng_flags.3,sup_drive
    jnb   v_eng_flags.2,sup_reset
    mov   r4,[v_idle_tq_i]                  ; idling: be ready to go on from what idle control holds
    cmp   r4,#0
    jmp   sge,sup_track_i
    mov   r4,#0
sup_track_i:
    add   r4,[ls_add]
    cmp   r4,[ls_imax]
    jmp   ule,sup_track_ok
    mov   r4,[ls_imax]
sup_track_ok:
    shl   r4,#4
    mov   [ls_i],r4
    mov   r4,[v_idle_tq_p]
    cmp   r4,#0
    jmp   sge,sup_track_p
    mov   r4,#0
sup_track_p:
    cmp   r4,[ls_pdmax]
    jmp   ule,sup_track_pd
    mov   r4,[ls_pdmax]
sup_track_pd:
    mov   [ls_pd],r4
    rets
sup_reset:
    mov   [ls_i],zeros
    mov   [ls_pd],zeros
    rets
sup_drive:
    mov   r12,[v_idle_target]
    sub   r12,[v_rpm]                       ; rpm missing
    mov   r5,#0                             ; r5 = quick torque
    cmp   r12,#0
    jmp   sle,sup_above
    cmp   r12,#400
    jmp   ule,sup_e_ok
    mov   r12,#400
sup_e_ok:
    movbz r13,[ls_up]
    mulu  r13,r12
    mov   r4,[mdl]
    shr   r4,#4
    add   r4,[ls_i]
    mov   r13,[ls_imax]
    shl   r13,#4
    cmp   r4,r13
    jmp   ule,sup_i_ok
    mov   r4,r13
sup_i_ok:
    mov   [ls_i],r4
    movbz r13,[ls_kp]
    mulu  r13,r12
    mov   r5,[mdl]
    shr   r5,#3
    jmp   uc,sup_falling
sup_above:
    neg   r12                               ; rpm too many
    cmp   r12,[ls_band]
    jmp   ule,sup_falling
    sub   r12,[ls_band]
    movbz r13,[ls_dn]
    mulu  r13,r12
    mov   r12,[mdl]
    shr   r12,#4
    mov   r4,[ls_i]
    cmp   r4,r12
    jmp   ugt,sup_fall_ok
    mov   r4,r12
sup_fall_ok:
    sub   r4,r12
    mov   [ls_i],r4
    jmp   uc,sup_quick
sup_falling:
    movb  rl4,[v_idle_grad_f]
    movbz r4,rl4
    cmp   r4,#128
    jmp   c,sup_quick
    neg   r4
    and   r4,#0xff
    movbz r13,[ls_kd]
    mulu  r13,r4
    add   r5,[mdl]
sup_quick:
    cmp   r5,[ls_pdmax]
    jmp   ule,sup_pd_ok
    mov   r5,[ls_pdmax]
sup_pd_ok:                                  ; first-order filter, 40 ms
    mov   r4,[ls_pd]
    sub   r5,r4
    ashr  r5,#2
    add   r4,r5
    mov   [ls_pd],r4
    rets

support_floor:
    calls tq_antistall_floor
    movb  rl4,[ls_on]
    cmpb  rl4,#1
    jmp   ne,floor_done
    movb  rl4,[v_antistall_div]
    cmpb  rl4,#0
    jmp   ne,floor_old                      ; worked out every fourth pass only
    mov   r4,[v_tq_min]
    mov   [ls_floor_raw],r4
floor_old:
    mov   r13,#0                            ; r13 = quick part, r4 = slow part
    mov   r4,#0
    jb    v_eng_flags.3,floor_drive
    jnb   v_eng_flags.2,floor_add           ; overrun, fuel cut, stopped: nothing
    mov   r4,[ls_add]                       ; back at idle: idle control's own I takes over
    cmp   r4,[ls_fade]
    jmp   ugt,floor_fade
    mov   r4,[ls_fade]
floor_fade:
    sub   r4,[ls_fade]
    jmp   uc,floor_add
floor_drive:
    mov   r13,[ls_pd]
    mov   r5,[v_idle_tq_p]                  ; the same for its P
    cmp   r5,#0
    jmp   sle,floor_slow
    sub   r13,r5
    jmp   sge,floor_slow
    mov   r13,#0
floor_slow:
    mov   r4,[ls_i]
    shr   r4,#4
    mov   r5,[v_idle_tq_i]                  ; what idle control's I is still ramping out
    cmp   r5,#0
    jmp   sle,floor_add
    sub   r4,r5
    jmp   sge,floor_add
    mov   r4,#0
floor_add:
    mov   [ls_add],r4
    add   r4,r13
    add   r4,[ls_floor_raw]
    mov   [v_tq_min],r4
floor_done:
    rets
""")

PATCHES = (AIR_LEAD, PUMP_PRIME, RAM_CLEAR, CRUISE_SNAP, FAN_LEAD, HEAT_AND_LOG, IDLE_SUPPORT, CLUTCH_START)
