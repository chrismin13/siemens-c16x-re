"""Changes to the ECU program O758301C, each switched by its own byte in unused calibration space.

A blank (0xFF) or zero switch leaves the stock behaviour, so the changed program runs every existing calibration like the stock program does,
and tuning stays a calibration job: the program is flashed once. Design and results: README.md.
"""
from dataclasses import dataclass, field

CODE = 0xE0D00                 # free flash 0xE0C98-0xE7FFF, inside the program CRC
CAL = 0x77CB0                  # free calibration 0x77CAF-0x77FFF, inside the calibration CRC; DPP1 addresses it as 0x7CB0
PAGE, OFFSET = CAL >> 14, CAL & 0x3FFF
RAM, RAM_END = 0xD780, 0xD800  # unused RAM: nothing in the program refers to 0xD77E-0xD7FF (128 B). Cleared once at start-up by RAM_CLEAR

FW = {                         # routines and variables of the stock program (ecu/simtec75/re/symbols)
    "axis_a_u8": 0xA3002, "split1d_u8": 0xA3168, "mul_shr_sat": 0xA4D2E, "sub_sat_u16": 0xA4EB2, "add_sat_u16": 0xA42E6,
    "add_sat_s16": 0xA4270, "sub_sat_s16": 0xA4E2A, "add_u16_s16_sat": 0xA4280, "add_u16_s16_sat_u16": 0xA42F4,
    "div_shl16_rnd_sat": 0xA4504, "sys_call_far_r4r5": 0xBFFF8,
    "hooked_call": 0xD0000, "fuel_pump_on": 0xD4E32, "v_pump_prime_tmr": 0xF674,
    "v_rpm32": 0xCADA, "v_rpm_grad": 0xCADB, "v_eng_flags": 0xFDBE, "v_air_flow_sp": 0xD760, "v_air_flow_cyl": 0xD6E8,
    "fan_output": 0xB663C, "v_fan_stage": 0xC805, "v_cru_tap_count": 0xC7DE, "v_cru_press_tmr": 0xC7E1, "v_cru_cmd_raw": 0xC7DC, "c_cru_hold_time": 0x0316, "v_ect": 0xCB55, "v_can_tx_ptr": 0xD12E, "v_can300_b7": 0xC768, "v_can510_ect": 0xC76A,
    "idle_pd_ctrl": 0xBB648, "idle_i_ctrl": 0xBB8D2, "idle_target_rpm": 0xC7EB8, "tq_antistall_floor": 0xD0A98,
    "v_tq_ctrl_flags": 0xFD6C, "v_idle_target": 0xE16A, "v_rpm_idle_ratio": 0xE172, "v_rpm": 0xE15A, "v_idle_grad_f": 0xC937,
    "v_idle_tq_p": 0xD3B4, "v_idle_tq_spark": 0xD3B6, "v_idle_tq_i": 0xD3B8, "v_idle_i_state": 0xC93C,
    "v_idle_i_acc_lo": 0xD3D2, "v_idle_i_acc": 0xD3D4,
    "v_tq_min": 0xE4D6, "v_antistall_div": 0xCB78, "mdl": 0xFE0E, "mdh": 0xFE0C,
    "v_clutch_flags": 0xFD40, "v_key_flags": 0xFD30, "v_starter_flags": 0xFD66, "v_pwr_flags": 0xFD8A,
    "v_out_cmd_flags": 0xFDE8, "v_can380_flags": 0xFD32, "v_flt_stored": 0xFD9E, "v_start_lockout": 0xCB3F,
    "v_crank_tmr": 0xE44E, "v_crank_reset": 0xCB42, "v_pump_off_req": 0xCBD2,
    "can_obj11": 0xEFB0, "can_obj12": 0xEFC0,                  # message objects of the OBD CAN controller that the program never uses
    # p3 Phase 1 stock symbols
    "air_upstream_pres": 0xC4CC8, "tq_pedal_demand": 0xD0814, "tq_cruise_maxsel": 0xD2220, "tq_target_from_demand": 0xD0BDE,
    "tq_loadchange_damping": 0xD1538,
    "v_pedal_pos": 0xCB35, "v_pedal1_full": 0xE442, "v_pedal1_hyst": 0xE44A, "c_ped1_min_u8": 0x03F4, "c_ped1_dead": 0x03F8,
    "v_pedal_demand": 0xE4BE, "v_standstill_blend": 0xE4C4, "v_rpm_f_ped_a": 0xE4C6, "v_rpm_f_ped_b": 0xE4C8, "v_sport_blend": 0xE4CA,
    "v_ped_flt_flags": 0xFDA4, "v_limp_flags": 0xFD34, "v_tq_flags": 0xFD70,
    "v_thr_limp_level": 0xC804, "v_mon_flags": 0xFD20,
    "v_gear": 0xCBC5, "v_vehicle_speed": 0xCBC6, "v_trans_mode": 0xCBBA,
    "v_tq_target": 0xE4E6, "v_tq_loss": 0xE646, "v_tq_loss_f": 0xE648, "v_ac_torque": 0xE5F6, "v_ac_flags": 0xFD9A,
    "v_tq_damped": 0xE58A, "v_tq_damped_prev": 0xE5BA, "v_tq_ind_req": 0xE588, "v_tq_damp_lag": 0xE58C, "v_res_slot": 0xE4EE,
    "v_oil_temp": 0xCB19, "v_ubatt": 0xCD3A,
    "v_cam_exh_tgt": 0xD63C, "v_cam_ex_tgt_raw": 0xD63D, "v_cam_in_tgt": 0xD508, "v_cam_in_flt": 0xD40C, "v_cam_in_pos_filt": 0xD41E, "v_cam_ex_pos_filt": 0xD552,
    "v_cam_load": 0xD402, "c_cam_exh_park": 0x0103, "cam_load_fault_snap": 0xBF856,
    # p3 Phase 2 stock symbols (cruise, fuel cut, crank fuel, telemetry, KWP2000 $3D)
    "cru_cancel_conditions": 0xB35D2, "cru_deviation_cancel": 0xB379C, "cru_state_machine": 0xB3ED2, "v_cru_flags": 0xFD3C, "v_cru_cmd": 0xC7BD,
    "v_cru_demand": 0xD18E, "v_cru_rpm_speed_ratio": 0xD184, "v_cru_ratio_engaged": 0xD19E, "v_cru_vtarget": 0xD19C, "v_veh_speed_f": 0xD1AC,
    "fuel_cut_pattern": 0xBB0DC, "v_cyl_cut_pattern": 0xC92F, "v_inj_skip_req": 0xF6C2,
    "v_start_prime_qty": 0xF6B6, "v_inj_quantity": 0xF6B2,
    "v_knk_retard_cyl": 0xCA5A, "v_misf_cyl_cnt": 0xE3F8, "v_lam_stft": 0xF464, "v_lam_ltft_mul": 0xF470, "v_air_charge_pred": 0xD6DE,
    "v_diag_req_ptr": 0xF422, "v_diag_len": 0xF428, "v_diag_nrc": 0xF435,
    # own runtime variables in RAM (0xD780-0xD7BF, 64 B)
    "fl_stage": RAM + 0, "fl_wait": RAM + 1, "oh_hot": RAM + 2, "fc_act": RAM + 3,
    "oh_wait": RAM + 4, "oh_next": RAM + 6,
    "ls_i": RAM + 8, "ls_add": RAM + 10, "ls_floor_raw": RAM + 12, "ls_pd": RAM + 14,
    "ct_held": RAM + 16, "sc_step": RAM + 18, "op_act": RAM + 20, "fc_prev": RAM + 21, "pf_dhi": RAM + 22,
    "fc_out": RAM + 24, "fi_tq": RAM + 26, "el_tq": RAM + 28, "el_vref": RAM + 30,
    "cs_tmr": RAM + 32, "cr_cl_tmr": RAM + 34, "cr_cl_hold": RAM + 36, "cr_soft_off": RAM + 37,
    "cr_dmd_f": RAM + 38, "pp_idle_s": RAM + 40, "pp_wait": RAM + 42, "op_st": RAM + 44, "tr_slot": RAM + 45,
    "tr_vrest": RAM + 46, "tr_vmin": RAM + 47, "tr_ect_pk": RAM + 48, "tr_oil_pk": RAM + 49,
    "tr_knk_pk": RAM + 50, "tr_misf_pk": RAM + 51, "tr_crk_ms": RAM + 52, "tr_rpm_dip": RAM + 54,
    "tr_post_tmr": RAM + 56, "tr_was_crk": RAM + 58, "lv_seq": RAM + 59, "lv_magic": RAM + 60, "lc_last": RAM + 62,
    # live-tunable RAM overlay (0xD7C0-0xD7FF, 64 B — loaded from flash at boot, writable via $3D after $27 01/02)
    "lv_base": RAM + 64,
    "lv_tl_a": RAM + 64, "lv_tl_b": RAM + 72,
    "lv_sc_on": RAM + 80, "lv_sc_min": RAM + 81, "lv_sc_jerk": RAM + 82, "lv_dr_on": RAM + 83,
    "lv_sc_band": RAM + 84, "lv_ls_res_max": RAM + 86, "lv_ls_res_rpm": RAM + 88,
    "lv_ls_res_ped": RAM + 90, "lv_ls_on": RAM + 91, "lv_ls_nostack": RAM + 92, "lv_ls_ns_gain": RAM + 93,
    "lv_pf_on": RAM + 94, "lv_pf_max": RAM + 95, "lv_p10_on": RAM + 96, "lv_al_on": RAM + 97,
    "lv_fc_on": RAM + 98, "lv_fc_step": RAM + 99, "lv_iz_on": RAM + 100, "lv_iz_band": RAM + 101,
    "lv_fi_on": RAM + 102, "lv_fi_nm": RAM + 103, "lv_el_on": RAM + 104, "lv_el_nm": RAM + 105,
    "lv_ac_on": RAM + 106, "lv_ac_cap": RAM + 107, "lv_cg_on": RAM + 108, "lv_cg_rpm": RAM + 109,
    "lv_cg_sec": RAM + 110, "lv_oi_on": RAM + 111, "lv_cr_sh_on": RAM + 112, "lv_cr_so_on": RAM + 113,
    "lv_cr_sm_on": RAM + 114, "lv_cr_so_rate": RAM + 115, "lv_vl_on": RAM + 116, "lv_vl_gain": RAM + 117,
    "lv_tl_on": RAM + 118, "lv_tr_on": RAM + 119, "lv_op_on": RAM + 120, "lv_dr_scale": RAM + 121,
    "lv_opm_on": RAM + 122, "lv_pp_dly_on": RAM + 123, "lv_cr_cl_max": RAM + 124, "lv_spare": RAM + 126,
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
    calls pub_lv_load
    rets

pub_lv_ensure:
    push  r4
    mov   r4,[lv_magic]
    cmp   r4,#0x5a5a
    jmp   eq,lve_ok
    calls pub_lv_load
lve_ok:
    pop   r4
    rets

pub_lv_load:
    push  r4
    push  r5
    push  r12
    push  r13
    ; Copy 8 fast-log word addresses (tl_a + tl_b -> lv_tl_a + lv_tl_b)
    mov   r12,#tl_a
    mov   r13,#lv_tl_a
    mov   r5,#8
lvl_log:
    mov   r4,[r12]
    mov   [r13],r4
    add   r12,#2
    add   r13,#2
    sub   r5,#1
    jmp   ne,lvl_log
    ; Copy live-tunable scalar knobs from flash calibration into RAM overlay (0xD7D0-0xD7FD)
    movb  rl4,[sc_on]
    movb  [lv_sc_on],rl4
    movb  rl4,[sc_min]
    movb  [lv_sc_min],rl4
    movb  rl4,[sc_jerk]
    movb  [lv_sc_jerk],rl4
    movb  rl4,[dr_on]
    movb  [lv_dr_on],rl4
    mov   r4,[sc_band]
    mov   [lv_sc_band],r4
    mov   r4,[ls_res_max]
    mov   [lv_ls_res_max],r4
    mov   r4,[ls_res_rpm]
    mov   [lv_ls_res_rpm],r4
    movb  rl4,[ls_res_ped]
    movb  [lv_ls_res_ped],rl4
    movb  rl4,[ls_on]
    movb  [lv_ls_on],rl4
    movb  rl4,[ls_nostack]
    movb  [lv_ls_nostack],rl4
    movb  rl4,[ls_ns_gain]
    movb  [lv_ls_ns_gain],rl4
    movb  rl4,[pf_on]
    movb  [lv_pf_on],rl4
    movb  rl4,[pf_max]
    movb  [lv_pf_max],rl4
    movb  rl4,[p10_on]
    movb  [lv_p10_on],rl4
    movb  rl4,[al_on]
    movb  [lv_al_on],rl4
    movb  rl4,[fc_on]
    movb  [lv_fc_on],rl4
    movb  rl4,[fc_step]
    movb  [lv_fc_step],rl4
    movb  rl4,[iz_on]
    movb  [lv_iz_on],rl4
    movb  rl4,[iz_band]
    movb  [lv_iz_band],rl4
    movb  rl4,[fi_on]
    movb  [lv_fi_on],rl4
    movb  rl4,[fi_nm]
    movb  [lv_fi_nm],rl4
    movb  rl4,[el_on]
    movb  [lv_el_on],rl4
    movb  rl4,[el_nm]
    movb  [lv_el_nm],rl4
    movb  rl4,[ac_on]
    movb  [lv_ac_on],rl4
    movb  rl4,[ac_cap]
    movb  [lv_ac_cap],rl4
    movb  rl4,[cg_on]
    movb  [lv_cg_on],rl4
    movb  rl4,[cg_rpm]
    movb  [lv_cg_rpm],rl4
    movb  rl4,[cg_sec]
    movb  [lv_cg_sec],rl4
    movb  rl4,[oi_on]
    movb  [lv_oi_on],rl4
    movb  rl4,[cr_sh_on]
    movb  [lv_cr_sh_on],rl4
    movb  rl4,[cr_so_on]
    movb  [lv_cr_so_on],rl4
    movb  rl4,[cr_sm_on]
    movb  [lv_cr_sm_on],rl4
    movb  rl4,[cr_so_rate]
    movb  [lv_cr_so_rate],rl4
    movb  rl4,[vl_on]
    movb  [lv_vl_on],rl4
    movb  rl4,[vl_gain]
    movb  [lv_vl_gain],rl4
    movb  rl4,[tl_on]
    movb  [lv_tl_on],rl4
    movb  rl4,[tr_on]
    movb  [lv_tr_on],rl4
    movb  rl4,[op_on]
    movb  [lv_op_on],rl4
    movb  rl4,[dr_scale]
    movb  [lv_dr_scale],rl4
    movb  rl4,[opm_on]
    movb  [lv_opm_on],rl4
    movb  rl4,[pp_dly_on]
    movb  [lv_pp_dly_on],rl4
    mov   r4,[cr_cl_max]
    mov   [lv_cr_cl_max],r4
    mov   [lv_spare],zeros
    calls pub_lv_clamp
    mov   r4,#0x5a5a
    mov   [lv_magic],r4
    pop   r13
    pop   r12
    pop   r5
    pop   r4
    rets

; Enforces hard safety ceilings and even word-alignment on the live-tunable RAM overlay.
pub_lv_clamp:
    push  r4
    push  r5
    push  r12
    ; Even-align all 8 fast-log RAM addresses so an odd word read can never trap the CPU
    mov   r12,#lv_tl_a
    mov   r5,#8
lvc_even:
    mov   r4,[r12]
    and   r4,#0xfffe
    mov   [r12],r4
    add   r12,#2
    sub   r5,#1
    jmp   ne,lvc_even
    ; Safety ceilings on live-tunable torque/RPM/time parameters.
    ; Preserve 0xFF/0xFFFF stock blank ONLY when the owning feature switch is OFF (!= 1);
    ; whenever a feature is ON (== 1), enforce its ceiling unconditionally so $3D 0xFF/0xFFFF cannot bypass it.
    mov   r4,[lv_ls_res_max]
    movb  rl5,[lv_ls_on]
    cmpb  rl5,#1
    jmp   eq,lvc_lrm_chk
    cmp   r4,#0xffff
    jmp   eq,lvc_lrr
lvc_lrm_chk:
    cmp   r4,#384                   ; <= 12.0 Nm spark cushion
    jmp   ule,lvc_lrr
    mov   r4,#384
    mov   [lv_ls_res_max],r4
lvc_lrr:
    mov   r4,[lv_ls_res_rpm]
    movb  rl5,[lv_ls_on]
    cmpb  rl5,#1
    jmp   eq,lvc_lrr_chk
    cmp   r4,#0xffff
    jmp   eq,lvc_fi
lvc_lrr_chk:
    cmp   r4,#2000                  ; <= 2000 rpm low-RPM spark cushion cutoff
    jmp   ule,lvc_fi
    mov   r4,#2000
    mov   [lv_ls_res_rpm],r4
lvc_fi:
    movbz r4,[lv_fi_nm]
    movb  rl5,[lv_fi_on]
    cmpb  rl5,#1
    jmp   eq,lvc_fi_chk
    cmp   r4,#0xff
    jmp   eq,lvc_el
lvc_fi_chk:
    cmp   r4,#8                     ; <= 8 Nm fan inrush
    jmp   ule,lvc_el
    movb  rl4,#8
    movb  [lv_fi_nm],rl4
lvc_el:
    movbz r4,[lv_el_nm]
    movb  rl5,[lv_el_on]
    cmpb  rl5,#1
    jmp   eq,lvc_el_chk
    cmp   r4,#0xff
    jmp   eq,lvc_ac
lvc_el_chk:
    cmp   r4,#8                     ; <= 8 Nm electrical dip catch
    jmp   ule,lvc_ac
    movb  rl4,#8
    movb  [lv_el_nm],rl4
lvc_ac:
    movbz r4,[lv_ac_cap]
    movb  rl5,[lv_ac_on]
    cmpb  rl5,#1
    jmp   eq,lvc_ac_chk
    cmp   r4,#0xff
    jmp   eq,lvc_cg
lvc_ac_chk:
    cmp   r4,#12                    ; <= 12 Nm A/C lag catch
    jmp   ule,lvc_cg
    movb  rl4,#12
    movb  [lv_ac_cap],rl4
lvc_cg:
    movbz r4,[lv_cg_rpm]
    movb  rl5,[lv_cg_on]
    cmpb  rl5,#1
    jmp   eq,lvc_cg_chk
    cmp   r4,#0xff
    jmp   eq,lvc_cgs
lvc_cg_chk:
    cmp   r4,#250                   ; <= +250 rpm cold-start glide
    jmp   ule,lvc_cgs
    movb  rl4,#250
    movb  [lv_cg_rpm],rl4
lvc_cgs:
    movbz r4,[lv_cg_sec]
    movb  rl5,[lv_cg_on]
    cmpb  rl5,#1
    jmp   eq,lvc_cgs_chk
    cmp   r4,#0xff
    jmp   eq,lvc_drs
lvc_cgs_chk:
    cmp   r4,#40                    ; <= 40 s cold-start glide
    jmp   ule,lvc_drs
    movb  rl4,#40
    movb  [lv_cg_sec],rl4
lvc_drs:
    movbz r4,[lv_dr_scale]
    movb  rl5,[lv_dr_on]
    cmpb  rl5,#1
    jmp   eq,lvc_drs_chk
    cmp   r4,#0xff
    jmp   eq,lvc_clm
lvc_drs_chk:
    cmp   r4,#64                    ; <= 2.0x Damping Air Reserve scale
    jmp   ule,lvc_clm
    movb  rl4,#64
    movb  [lv_dr_scale],rl4
lvc_clm:
    mov   r4,[lv_cr_cl_max]
    movb  rl5,[lv_cr_sh_on]
    cmpb  rl5,#1
    jmp   eq,lvc_clm_chk
    cmp   r4,#0xffff
    jmp   eq,lvc_scb
lvc_clm_chk:
    cmp   r4,#500                   ; <= 5.0 s max clutch shift hold
    jmp   ule,lvc_scb
    mov   r4,#500
    mov   [lv_cr_cl_max],r4
lvc_scb:
    mov   r4,[lv_sc_band]
    movb  rl5,[lv_sc_on]
    cmpb  rl5,#1
    jmp   eq,lvc_scb_chk
    cmp   r4,#0xffff
    jmp   eq,lvc_pfm
lvc_scb_chk:
    cmp   r4,#255                   ; <= +-8.0 Nm (guarantees 256*255 fits u16)
    jmp   ule,lvc_pfm
    mov   r4,#255
    mov   [lv_sc_band],r4
lvc_pfm:
    movbz r4,[lv_pf_max]
    movb  rl5,[lv_pf_on]
    cmpb  rl5,#1
    jmp   eq,lvc_pfm_chk
    cmp   r4,#0xff
    jmp   eq,lvc_nsg
lvc_pfm_chk:
    cmp   r4,#60                    ; <= 23.5% pedal (guarantees 60*1024 fits u16)
    jmp   ule,lvc_nsg
    movb  rl4,#60
    movb  [lv_pf_max],rl4
lvc_nsg:
    movbz r4,[lv_ls_ns_gain]
    movb  rl5,[lv_ls_nostack]
    cmpb  rl5,#1
    jmp   eq,lvc_nsg_chk
    cmp   r4,#0xff
    jmp   eq,lvc_lrp
lvc_nsg_chk:
    cmp   r4,#128                   ; <= 4.0 Nm/count (guarantees 255*128 fits u16)
    jmp   ule,lvc_lrp
    movb  rl4,#128
    movb  [lv_ls_ns_gain],rl4
lvc_lrp:
    movbz r4,[lv_ls_res_ped]
    movb  rl5,[lv_ls_on]
    cmpb  rl5,#1
    jmp   eq,lvc_lrp_chk
    cmp   r4,#0xff
    jmp   eq,lvc_izb
lvc_lrp_chk:
    cmp   r4,#100                   ; <= 39% pedal (guarantees 384*50 fits u16)
    jmp   ule,lvc_izb
    movb  rl4,#100
    movb  [lv_ls_res_ped],rl4
lvc_izb:
    movbz r4,[lv_iz_band]
    movb  rl5,[lv_iz_on]
    cmpb  rl5,#1
    jmp   eq,lvc_izb_chk
    cmp   r4,#0xff
    jmp   eq,lvc_fcs
lvc_izb_chk:
    cmp   r4,#60                    ; <= +600 rpm
    jmp   ule,lvc_fcs
    movb  rl4,#60
    movb  [lv_iz_band],rl4
lvc_fcs:
    movbz r4,[lv_fc_step]
    movb  rl5,[lv_fc_on]
    cmpb  rl5,#1
    jmp   eq,lvc_fcs_chk
    cmp   r4,#0xff
    jmp   eq,lvc_csr
lvc_fcs_chk:
    cmp   r4,#128                   ; <= 4.0 Nm/10 ms
    jmp   ule,lvc_csr
    movb  rl4,#128
    movb  [lv_fc_step],rl4
lvc_csr:
    movbz r4,[lv_cr_so_rate]
    movb  rl5,[lv_cr_so_on]
    cmpb  rl5,#1
    jmp   eq,lvc_csr_chk
    cmp   r4,#0xff
    jmp   eq,lvc_vlg
lvc_csr_chk:
    cmp   r4,#0
    jmp   eq,lvc_vlg                ; 0 = off (instant cut)
    cmp   r4,#15
    jmp   nc,lvc_csr_hi
    movb  rl4,#15                   ; >= 15 (120/10ms -> <=2.7 s even from 100% cruise, inside L2 3.4 s window)
    movb  [lv_cr_so_rate],rl4
lvc_csr_hi:
    cmp   r4,#100
    jmp   ule,lvc_vlg
    movb  rl4,#100
    movb  [lv_cr_so_rate],rl4
lvc_vlg:
    movbz r4,[lv_vl_gain]
    movb  rl5,[lv_vl_on]
    cmpb  rl5,#1
    jmp   eq,lvc_vlg_chk
    cmp   r4,#0xff
    jmp   eq,lvc_done
lvc_vlg_chk:
    cmp   r4,#64
    jmp   ule,lvc_done
    movb  rl4,#64
    movb  [lv_vl_gain],rl4
lvc_done:
    pop   r12
    pop   r5
    pop   r4
    rets
""")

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
    calls pub_lv_ensure
    mov   r12,[v_air_flow_sp]
    movb  rl4,[lv_al_on]
    cmpb  rl4,#1
    jmp   ne,done
    jb    v_eng_flags.0,done
    jb    v_eng_flags.1,done
    jb    v_eng_flags.2,done
    jb    v_mon_flags.11,done
    movb  rl4,[v_thr_limp_level]
    cmpb  rl4,#0
    jmp   ne,done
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
    movbz r4,[op_st]
    and   r4,#2
    jmp   ne,prime_done             ; oil-prime mode armed: do not pressurize fuel rail
    mov   r12,#3
    mov   [v_pump_prime_tmr],r12
    calls fuel_pump_on
prime_done:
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
    mov   r4,[cs_grid]
    cmp   r4,#0
    jmp   ne,up_div_ok
    calls add_sat_u16               ; zero-grid guard: fall back safely to stock
    rets
up_div_ok:
    add   r12,[cs_near]
    mov   [mdl],r12
    mov   r12,r4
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
    mov   r4,[cs_grid]
    cmp   r4,#0
    jmp   ne,down_div_ok
    calls sub_sat_u16               ; zero-grid guard: fall back safely to stock
    rets
down_div_ok:
    sub   r12,[cs_near]
    add   r12,r4
    sub   r12,#1
    mov   [mdl],r12
    mov   r12,r4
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
    "clutch_start",
    ((0xCE35E, "f3f242cb", "start_count"), (0xCE4AE, "f3f23fcb", "start_allowed"), (0xCE43A, "f2fc4ee4", "start_goes_on"),
     (0xD5ED6, "f6f4b6f6", "prime_cut"), (0xD60EC, "f6f9b2f6", "crank_cut"), (0xD0D00, "da0bdcb0", "seg_cut")),
    items=(
        Item("ct_on", 0x5A, "b", 0xFF, "1 = the starter needs the clutch pedal"),
        Item("ct_hold", 0x5C, "w", 0, "key held this long starts without it, 10 ms"),
        Item("opm_on", 0x99, "b", 0xFF, "1 = safe oil-prime/clear-flood mode via Cruise Cancel + flashing cluster MIL"),
        Item("pp_dly_on", 0x9A, "b", 0xFF, "1 = delayed crank pre-prime after long fuel-pump idle (continuous clutch check)"),
        Item("pp_dly_t", 0x9B, "b", 0, "pre-prime wait before starter engages, 10 ms (150 = 1.5 s)"),
        Item("pp_idle_thr", 0x9C, "w", 0, "pump-off seconds before delayed crank pre-prime triggers (180 = 3 min)"),
    ),
    source="""
; FD30.14 = key in start, FD66.5 = starter on, FD40.7 = clutch pressed, FD40.8/.9 = brake switches, FD9E.10 = P0704.
; FD32.2 = CAN 0x380 cruise switches valid, FD32.3 = Cruise Cancel switch pressed.
start_count:                        ; every 10 ms pass in sys_starter_ctrl_task
    calls pub_lv_ensure
    jnb   v_key_flags.14,count_clear
    jb    v_starter_flags.5,count_clear
    mov   r4,[ct_held]
    add   r4,#1
    jmp   eq,count_after_ct
    mov   [ct_held],r4
    jmp   uc,count_after_ct
count_clear:
    mov   [ct_held],zeros
count_after_ct:
    ; --- Safe Oil-Prime / Clear-Flood state machine (op_st: b0=saw_rel, b1=armed, b2=aborted) ---
    movb  rl4,[lv_opm_on]
    cmpb  rl4,#1
    jmp   ne,opm_clr_all
    jb    v_eng_flags.0,opm_chk_can
    jb    v_eng_flags.1,opm_chk_can
opm_clr_all:
    movb  [op_st],zeros
    jmp   uc,pp_tick
opm_chk_can:
    jnb   v_can380_flags.2,opm_disarm   ; CAN 0x380 missing or parity/counter fault -> disarm
    jnb   v_can380_flags.3,opm_released ; Cancel released -> record saw_rel & clear armed/abort
    ; Cancel is pressed: check gas (> 3%) or brake override first
    movbz r4,[v_pedal_pos]
    cmp   r4,#8
    jmp   ugt,opm_abort
    jb    v_clutch_flags.8,opm_abort
    jb    v_clutch_flags.9,opm_abort
    movbz r5,[op_st]
    and   r5,#5                         ; need saw_rel (b0=1) and not aborted (b2=0)
    cmp   r5,#1
    jmp   ne,pp_tick
    cmp   r4,#6                         ; arm only with foot off gas (<= 2.3%)
    jmp   ugt,pp_tick
    movb  rl4,#3                        ; b0=saw_rel | b1=armed
    movb  [op_st],rl4
    jmp   uc,pp_tick
opm_released:
    movb  rl4,#1                        ; b0=saw_rel, b1=0, b2=0
    movb  [op_st],rl4
    jmp   uc,pp_tick
opm_abort:
    movbz r4,[op_st]
    and   r4,#1
    or    r4,#4                         ; b2=aborted until Cancel is released
    movb  [op_st],rl4
    jmp   uc,pp_tick
opm_disarm:
    movbz r4,[op_st]
    and   r4,#0xfd                      ; clear b1=armed
    movb  [op_st],rl4
    ; --- Delayed crank pre-prime timer (continuously checks key + clutch!) ---
pp_tick:
    mov   r4,[pp_wait]
    cmp   r4,#0
    jmp   eq,sc_done
    movb  rl5,[lv_pp_dly_on]
    cmpb  rl5,#1
    jmp   ne,pp_cancel
    jnb   v_eng_flags.0,pp_cancel
    jnb   v_pwr_flags.11,pp_cancel
    jnb   v_key_flags.14,pp_cancel      ; key let go -> cancel pre-prime wait
    movbz r5,[op_st]
    and   r5,#2
    jmp   ne,pp_cancel                  ; oil-prime armed -> do not prime fuel
    movb  rl5,[ct_on]
    cmpb  rl5,#1
    jmp   ne,pp_dec
    jb    v_clutch_flags.7,pp_dec
    jb    v_flt_stored.10,pp_dec
    mov   r5,[ct_held]
    cmp   r5,[ct_hold]
    jmp   nc,pp_dec                     ; 3 s key-hold clutch override stays valid during pre-prime
    jmp   uc,pp_cancel                  ; clutch lifted -> cancel pre-prime immediately!
pp_dec:
    sub   r4,#1
    mov   [pp_wait],r4
    cmp   r4,#0
    jmp   ne,sc_done
    mov   [pp_idle_s],zeros             ; prime complete: allow crank now!
    jmp   uc,sc_done
pp_cancel:
    mov   [pp_wait],zeros
sc_done:
    movb  rl1,[v_crank_reset]           ; replaced instruction; conditional jump follows
    rets

start_allowed:                          ; key held, ignition on, engine stopped. rl1 = 0 lets starter begin
    movb  rl1,[v_start_lockout]
    jmp   ne,allowed_done
    movb  rl4,[ct_on]
    cmpb  rl4,#1
    jmp   ne,chk_preprime
    jb    v_clutch_flags.7,chk_preprime
    jb    v_flt_stored.10,chk_preprime
    mov   r4,[ct_held]
    cmp   r4,[ct_hold]
    jmp   nc,chk_preprime
    jmp   uc,allowed_no
chk_preprime:
    movb  rl4,[lv_pp_dly_on]
    cmpb  rl4,#1
    jmp   ne,allowed_yes
    movbz r4,[op_st]
    and   r4,#2
    jmp   ne,allowed_yes                ; oil-prime armed: crank right away without fuel pump prime
    mov   r4,[pp_wait]
    cmp   r4,#0
    jmp   ne,allowed_no                 ; still counting down pre-prime (check BEFORE pp_idle_s!)
    mov   r4,[pp_idle_s]
    cmp   r4,[pp_idle_thr]
    jmp   c,allowed_yes                 ; pump ran recently -> crank immediately
    movbz r4,[pp_dly_t]
    cmp   r4,#0
    jmp   eq,allowed_yes
    mov   [pp_wait],r4                  ; start 1.5 s pre-prime now, hold starter off until countdown finishes
    mov   r12,#3
    mov   [v_pump_prime_tmr],r12
    calls fuel_pump_on
allowed_no:
    movb  rl1,#1
    cmpb  rl1,#0
    rets
allowed_yes:
    movb  rl1,#0
    cmpb  rl1,#0
allowed_done:
    rets

start_goes_on:                          ; starter running, key let go: r12 = crank time
    mov   r12,[v_crank_tmr]
    movb  rl4,[ct_on]
    cmpb  rl4,#1
    jmp   ne,goes_on_done
    jb    v_clutch_flags.7,goes_on_done
    mov   r12,#0xffff                   ; clutch up: stop now
goes_on_done:
    rets

prime_cut:                              ; 0d5ed6: mov [v_start_prime_qty], r4
    movbz r5,[op_st]
    and   r5,#2
    jmp   eq,pc_stock
    mov   [v_start_prime_qty],zeros
    rets
pc_stock:
    mov   [v_start_prime_qty],r4
    rets

crank_cut:                              ; 0d60ec: mov [v_inj_quantity], r9 (crank branch)
    movbz r5,[op_st]
    and   r5,#2
    jmp   eq,cc_stock
    mov   [v_inj_quantity],zeros
    rets
cc_stock:
    mov   [v_inj_quantity],r9
    rets

seg_cut:                                ; 0d0d00: calls fuel_cut_pattern in tq_cyl_cut_apply (every 10 ms, incl. cranking)
    calls fuel_cut_pattern
    movbz r4,[op_st]
    and   r4,#2
    jmp   eq,seg_cut_done
    movb  rl4,#8
    movb  [v_cyl_cut_pattern],rl4
    mov   r4,#0x80ff                    ; skip all 8 of 8 injector events while oil-prime is armed
    mov   [v_inj_skip_req],r4
seg_cut_done:
    rets
""")

FAN_LEAD = Patch(
    "fan_lead", ((0xB65A8, "da0b3c66", "fan_step"), (0xB6744, "f3fc05c8", "fan_relay_b"), (0xB674E, "c2fc05c8", "fan_relay_w")),
    items=(
        Item("fl_dly", 0x26, "b", 0xFF, "relay this many 100 ms passes after the torque; 0 or 0xFF = together"),
        Item("fi_on", 0x88, "b", 0xFF, "1 = short decaying inrush pulse 100 ms before fan relay closes"),
        Item("fi_nm", 0x89, "b", 0, "fan inrush pulse amplitude in whole Nm (4 = +4.0 Nm)"),
    ),
    source="""
; The fan stage 0xC805 changes as before and with it the torque for the fan (tq_fan_load). Only the relays follow a rising stage later.
; When fl_stage steps UP (100 ms before cool_fan_output closes the relay on the next pass), triggers a short decaying inrush pulse fi_tq
; so intake air fills just ahead of the electrical load hit.
fan_step:                           ; in place of the only call of cool_fan_output, every 100 ms
    calls pub_lv_ensure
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
    movbz r12,[fl_stage]
    movbz r13,rl4
    cmp   r13,r12
    jmp   ule,fan_store             ; not rising
    movb  rl5,[lv_fi_on]
    cmpb  rl5,#1
    jmp   ne,fan_store
    movbz r12,[lv_fi_nm]
    shl   r12,#5                    ; whole Nm -> 1/32 Nm
    mov   [fi_tq],r12
fan_store:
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
        Item("tl_id", 0x38, "w", 0, "CAN id of the first log frame (0x7F0); 0x7F1..0x7F6 follow"),
        Item("tl_a", 0x3A, "words", None, "four RAM words of the first frame, even addresses (live-swappable via $3D)"),
        Item("tl_b", 0x42, "words", None, "four RAM words of the second, even addresses (live-swappable via $3D)"),
        Item("tr_on", 0x9E, "b", 0xFF, "1 = 4 Hz rich telemetry (0x7F2-0x7F6) + trip flight recorder"),
    ),
    source="""
; Every 10 ms, only while the ECU is allowed to send on the OBD CAN. Uses message objects 11 and 12 (stock leaves both invalid).
; Object 11: overheat chime (priority) or 100 Hz fast log 0x7F0.
; Object 12: 80 Hz fast log 0x7F1, interleaved with 4 Hz rich telemetry 0x7F2-0x7F6 on tr_slot = 4, 9, 14, 19, 24.
can_extra:
    mov   [v_can_tx_ptr],r12        ; the replaced instruction
    calls pub_lv_ensure
    push  r8
    push  r9
    calls heat_check
    calls flight_rec_update
    ; Advance tr_slot 0..24 and check if this tick sends a rich telemetry frame on can_obj12
    movb  rl4,[lv_tr_on]
    cmpb  rl4,#1
    jmp   ne,try_log_b
    movbz r12,[tr_slot]
    mov   r13,r12
    add   r13,#1
    cmp   r13,#25
    jmp   c,tr_sl_ok
    mov   r13,#0
tr_sl_ok:
    mov   r4,r13
    movb  [tr_slot],rl4
    cmp   r12,#4
    jmp   ne,tr_chk_9
    calls send_7f2
    jmp   uc,try_log_a
tr_chk_9:
    cmp   r12,#9
    jmp   ne,tr_chk_14
    calls send_7f3
    jmp   uc,try_log_a
tr_chk_14:
    cmp   r12,#14
    jmp   ne,tr_chk_19
    calls send_7f4
    jmp   uc,try_log_a
tr_chk_19:
    cmp   r12,#19
    jmp   ne,tr_chk_24
    calls send_7f5
    jmp   uc,try_log_a
tr_chk_24:
    cmp   r12,#24
    jmp   ne,try_log_b
    calls send_7f6
    jmp   uc,try_log_a
try_log_b:
    movb  rl4,[lv_tl_on]
    cmpb  rl4,#2
    jmp   ne,try_log_a
    mov   r8,#can_obj12
    mov   r9,#lv_tl_b
    mov   r12,[tl_id]
    add   r12,#1
    calls send_words
try_log_a:
    movb  rl4,[lv_tl_on]
    cmpb  rl4,#1
    jmp   eq,do_log_a
    cmpb  rl4,#2
    jmp   ne,extra_done
do_log_a:
    mov   r8,#can_obj11
    mov   r9,#lv_tl_a
    mov   r12,[tl_id]
    calls send_words
extra_done:
    pop   r9
    pop   r8
    rets

; --- Rich telemetry frames 0x7F2..0x7F6 on can_obj12 (4 Hz each) ---
send_7f2:                           ; Cams, oil temp, cruise set km/h, status flags
    mov   r8,#can_obj12
    mov   r12,[tl_id]
    add   r12,#2
    mov   r13,#8
    calls open_object
    jmp   c,f2_ret
    movb  rl4,[v_cam_in_tgt]
    movb  [r5],rl4
    add   r5,#1
    movb  rl4,[v_cam_in_pos_filt]
    movb  [r5],rl4
    add   r5,#1
    movb  rl4,[v_cam_exh_tgt]
    movb  [r5],rl4
    add   r5,#1
    movb  rl4,[v_cam_ex_pos_filt]
    movb  [r5],rl4
    add   r5,#1
    movb  rl4,[v_oil_temp]
    movb  [r5],rl4
    add   r5,#1
    mov   r4,[v_cru_vtarget]
    shr   r4,#7                     ; whole km/h
    movb  [r5],rl4
    add   r5,#1
    ; status byte 0: b0=op_act, b1=op_st.1(oil-prime), b2=cr_cl_hold, b3=cr_soft_off, b4=fc_act, b5=oh_hot, b6..7=fan_stage
    mov   r12,#0
    movb  rl4,[op_act]
    cmpb  rl4,#1
    jmp   ne,f2_b1
    or    r12,#1
f2_b1:
    movbz r4,[op_st]
    and   r4,#2
    or    r12,r4
    movb  rl4,[cr_cl_hold]
    cmpb  rl4,#1
    jmp   ne,f2_b3
    or    r12,#4
f2_b3:
    movb  rl4,[cr_soft_off]
    cmpb  rl4,#1
    jmp   ne,f2_b4
    or    r12,#8
f2_b4:
    movb  rl4,[fc_act]
    cmpb  rl4,#1
    jmp   ne,f2_b5
    or    r12,#16
f2_b5:
    movb  rl4,[oh_hot]
    cmpb  rl4,#1
    jmp   ne,f2_b6
    or    r12,#32
f2_b6:
    movbz r4,[v_fan_stage]
    and   r4,#3
    shl   r4,#6
    or    r12,r4
    mov   r4,r12
    movb  [r5],rl4
    add   r5,#1
    ; status byte 1: b0=A/C on, b1=vl_on, b2..7=lv_seq
    movbz r4,[lv_seq]
    shl   r4,#2
    jnb   v_ac_flags.0,f2_vl
    or    r4,#1
f2_vl:
    movb  rl5,[lv_vl_on]
    cmpb  rl5,#1
    jmp   ne,f2_fin
    or    r4,#2
f2_fin:
    movb  [r5],rl4
    mov   r4,#0x6695
    mov   [r8],r4
f2_ret:
    rets

send_7f3:                           ; Per-cylinder knock retard (4B) + misfire counts low bytes (4B)
    mov   r8,#can_obj12
    mov   r12,[tl_id]
    add   r12,#3
    mov   r13,#8
    calls open_object
    jmp   c,f3_ret
    mov   r9,#v_knk_retard_cyl
    mov   r13,#4
f3_knk:
    movb  rl4,[r9]
    movb  [r5],rl4
    add   r5,#1
    add   r9,#1
    sub   r13,#1
    jmp   ne,f3_knk
    mov   r9,#v_misf_cyl_cnt
    mov   r13,#4
f3_misf:
    movb  rl4,[r9]
    movb  [r5],rl4
    add   r5,#1
    add   r9,#2
    sub   r13,#1
    jmp   ne,f3_misf
    mov   r4,#0x6695
    mov   [r8],r4
f3_ret:
    rets

send_7f4:                           ; STFT (s16), LTFT_mul (s16), air_charge_pred (u16), ubatt (u8), gear (u8)
    mov   r8,#can_obj12
    mov   r12,[tl_id]
    add   r12,#4
    mov   r13,#8
    calls open_object
    jmp   c,f4_ret
    mov   r4,[v_lam_stft]
    calls put_w
    mov   r4,[v_lam_ltft_mul]
    calls put_w
    mov   r4,[v_air_charge_pred]
    calls put_w
    movb  rl4,[v_ubatt]
    movb  [r5],rl4
    add   r5,#1
    movb  rl4,[v_gear]
    movb  [r5],rl4
    mov   r4,#0x6695
    mov   [r8],r4
f4_ret:
    rets

send_7f5:                           ; Flight recorder A: vrest, vmin, crank_ms(u16), ect_pk, oil_pk, knk_pk, misf_pk
    mov   r8,#can_obj12
    mov   r12,[tl_id]
    add   r12,#5
    mov   r13,#8
    calls open_object
    jmp   c,f5_ret
    movb  rl4,[tr_vrest]
    movb  [r5],rl4
    add   r5,#1
    movb  rl4,[tr_vmin]
    movb  [r5],rl4
    add   r5,#1
    mov   r4,[tr_crk_ms]
    calls put_w
    movb  rl4,[tr_ect_pk]
    movb  [r5],rl4
    add   r5,#1
    movb  rl4,[tr_oil_pk]
    movb  [r5],rl4
    add   r5,#1
    movb  rl4,[tr_knk_pk]
    movb  [r5],rl4
    add   r5,#1
    movb  rl4,[tr_misf_pk]
    movb  [r5],rl4
    mov   r4,#0x6695
    mov   [r8],r4
f5_ret:
    rets

send_7f6:                           ; Flight recorder B: rpm_dip(u16), idle_target(u16), lc_last(u16), pp_idle_s(u16)
    mov   r8,#can_obj12
    mov   r12,[tl_id]
    add   r12,#6
    mov   r13,#8
    calls open_object
    jmp   c,f6_ret
    mov   r4,[tr_rpm_dip]
    calls put_w
    mov   r4,[v_idle_target]
    calls put_w
    mov   r4,[lc_last]
    calls put_w
    mov   r4,[pp_idle_s]
    calls put_w
    mov   r4,#0x6695
    mov   [r8],r4
f6_ret:
    rets

put_w:
    movb  [r5],rl4
    add   r5,#1
    movb  [r5],rh4
    add   r5,#1
    rets

flight_rec_update:
    movb  rl4,[lv_tr_on]
    cmpb  rl4,#1
    jmp   ne,fr_done
    jb    v_eng_flags.1,fr_crank
    jb    v_starter_flags.5,fr_crank
    jb    v_eng_flags.0,fr_stopped
    ; Engine running: check edge out of crank/stop -> arm 5 s post-start RPM dip window
    movb  rl4,[tr_was_crk]
    cmpb  rl4,#1
    jmp   ne,fr_run_track
    movb  rl4,#2
    movb  [tr_was_crk],rl4
    mov   r4,#500                   ; 5.0 s post-start dip window
    mov   [tr_post_tmr],r4
    mov   r4,#0xffff
    mov   [tr_rpm_dip],r4
fr_run_track:
    mov   r4,[tr_post_tmr]
    cmp   r4,#0
    jmp   eq,fr_peaks
    sub   r4,#1
    mov   [tr_post_tmr],r4
    mov   r12,[v_rpm]
    cmp   r12,[tr_rpm_dip]
    jmp   nc,fr_peaks
    mov   [tr_rpm_dip],r12
fr_peaks:
    movbz r4,[v_ect]
    movbz r5,[tr_ect_pk]
    cmp   r4,r5
    jmp   ule,fr_oil
    movb  [tr_ect_pk],rl4
fr_oil:
    movbz r4,[v_oil_temp]
    movbz r5,[tr_oil_pk]
    cmp   r4,r5
    jmp   ule,fr_knk
    movb  [tr_oil_pk],rl4
fr_knk:
    mov   r9,#v_knk_retard_cyl
    mov   r13,#4
    movbz r5,[tr_knk_pk]
fr_knk_loop:
    movb  rl4,[r9]
    movbz r4,rl4
    cmp   r4,#0x80
    jmp   nc,fr_knk_next
    mov   r12,#0x80
    sub   r12,r4                    ; retard magnitude
    cmp   r12,r5
    jmp   ule,fr_knk_next
    mov   r5,r12
fr_knk_next:
    add   r9,#1
    sub   r13,#1
    jmp   ne,fr_knk_loop
    mov   r4,r5
    movb  [tr_knk_pk],rl4
    ; Sum 4 cylinder misfire counts (clamped 255) and keep sticky trip peak
    mov   r9,#v_misf_cyl_cnt
    mov   r13,#4
    mov   r12,#0
fr_misf_loop:
    mov   r4,[r9]
    add   r12,r4
    cmp   r12,#255
    jmp   ule,fr_misf_n
    mov   r12,#255
fr_misf_n:
    add   r9,#2
    sub   r13,#1
    jmp   ne,fr_misf_loop
    movbz r5,[tr_misf_pk]
    cmp   r12,r5
    jmp   ule,fr_done
    mov   r4,r12
    movb  [tr_misf_pk],rl4
fr_done:
    rets
fr_stopped:
    movb  rl4,[v_ubatt]
    movb  [tr_vrest],rl4
    movb  [tr_was_crk],zeros
    rets
fr_crank:
    movb  rl4,[tr_was_crk]
    cmpb  rl4,#1
    jmp   eq,fr_crk_cont
    movb  rl4,#1
    movb  [tr_was_crk],rl4
    mov   [tr_crk_ms],zeros
    movb  rl4,#0xff
    movb  [tr_vmin],rl4
fr_crk_cont:
    mov   r4,[tr_crk_ms]
    add   r4,#1
    cmp   r4,#6000
    jmp   nc,fr_crk_v
    mov   [tr_crk_ms],r4
fr_crk_v:
    movbz r4,[v_ubatt]
    movbz r5,[tr_vmin]
    cmp   r4,r5
    jmp   nc,fr_done
    movb  [tr_vmin],rl4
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
    ; Flash MIL while oil-prime mode is ARMED so the driver has unambiguous IPC cluster feedback
    movbz r4,[op_st]
    and   r4,#2
    jmp   ne,lamp_flash
    movb  rl4,[oh_lamp]
    cmpb  rl4,#1
    jmp   ne,lamp_done
    movb  rl4,[oh_hot]
    cmpb  rl4,#1
    jmp   ne,lamp_done
lamp_flash:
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
    "idle_support",
    ((0xCE7DA, "da0b48b6", "support_pd"), (0xCE782, "da0d980a", "support_floor"), (0xCE732, "da0bd2b8", "idle_i_freeze")),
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
        Item("ls_nostack", 0x78, "b", 0xFF, "1 = hand off wound-up idle I to light pedal above idle rpm instead of stacking"),
        Item("ls_ns_gain", 0x79, "b", 0, "idle I handoff per pedal count, 1/32 Nm (32 = 1.0 Nm/count)"),
        Item("fc_on", 0x84, "b", 0xFF, "1 = silky fuel-cut re-entry ramp on 0-pedal coast to idle"),
        Item("fc_step", 0x85, "b", 0, "fuel-cut re-entry torque step per 10 ms, 1/32 Nm (40 = 1.25 Nm/10 ms)"),
        Item("iz_on", 0x86, "b", 0xFF, "1 = freeze negative idle-I integration while coasting above idle target"),
        Item("iz_band", 0x87, "b", 0, "RPM above idle target / 10 to freeze negative idle I (10 = +100 rpm)"),
        Item("el_on", 0x8A, "b", 0xFF, "1 = fast electrical-load catch on sudden battery voltage dips"),
        Item("el_nm", 0x8B, "b", 0, "max electrical-load dip catch torque, whole Nm (4 = +4.0 Nm)"),
        Item("ac_on", 0x8C, "b", 0xFF, "1 = fast A/C compressor load catch (eliminates 1.28 s loss filter lag)"),
        Item("ac_cap", 0x8D, "b", 0, "max fast A/C load lead, whole Nm (8 = +8.0 Nm)"),
    ),
    source="""
; Stock idle control is switched off by any touch of the pedal. This keeps a part of it: torque is only ever added, only below about the idle speed.
; All added torque goes into v_tq_min (0xE4D6), which Level 2 allows up to +50 Nm over its own estimate (0x73A88).
; Phase 2 adds: (1) silky fuel-cut re-entry ramp on 0-pedal return to idle, (2) fan inrush + electrical-dip + fast A/C load catches,
; and (3) coasting negative idle-I freeze.
support_pd:
    calls idle_pd_ctrl
    calls pub_lv_ensure
    movb  rl4,[lv_ls_on]
    cmpb  rl4,#1
    jmp   eq,sup_active
    rets
sup_active:
    jb    v_tq_ctrl_flags.14,sup_reset
    jb    v_mon_flags.11,sup_reset
    movb  rl4,[v_thr_limp_level]
    cmpb  rl4,#0
    jmp   ne,sup_reset
    jb    v_eng_flags.0,sup_reset
    jb    v_eng_flags.1,sup_reset
    jb    v_eng_flags.3,sup_drive
    jnb   v_eng_flags.2,sup_reset
    mov   r4,[v_idle_tq_i]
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
    sub   r12,[v_rpm]
    mov   r5,#0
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
    neg   r12
    cmp   r12,[ls_band]
    jmp   ule,sup_falling
    sub   r12,[ls_band]
    cmp   r12,#500                  ; clamp before mulu to prevent 16-bit overflow at high RPM
    jmp   ule,sup_abv_ok
    mov   r12,#500
sup_abv_ok:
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
sup_pd_ok:
    mov   r4,[ls_pd]
    sub   r5,r4
    ashr  r5,#2
    add   r4,r5
    mov   [ls_pd],r4
    rets

support_floor:
    calls tq_antistall_floor
    calls pub_lv_ensure
    ; Track fuel-cut exit edge unconditionally when fc_on == 1
    movb  rl4,[lv_fc_on]
    cmpb  rl4,#1
    jmp   ne,fc_clr_state
    jb    v_eng_flags.5,fc_in_cut
    movb  rl4,[fc_prev]
    cmpb  rl4,#1
    jmp   ne,fc_edge_done
    movb  [fc_prev],zeros
    jb    v_eng_flags.0,fc_edge_done
    jb    v_eng_flags.1,fc_edge_done
    movbz r4,[v_pedal_pos]
    cmp   r4,#0
    jmp   ne,fc_edge_done           ; pedal pressed -> instant torque, no ramp!
    movb  rl4,#1
    movb  [fc_act],rl4
    mov   r4,[v_tq_loss]
    mov   [fc_out],r4
    jmp   uc,fc_edge_done
fc_in_cut:
    movb  rl4,#1
    movb  [fc_prev],rl4
    movb  [fc_act],zeros
    mov   r4,[v_tq_loss]
    mov   [fc_out],r4
    jmp   uc,fc_edge_done
fc_clr_state:
    movb  [fc_prev],zeros
    movb  [fc_act],zeros
fc_edge_done:
    ; Keep raw stock floor updated every 4th pass (when tq_antistall_floor actually ran)
    movb  rl4,[v_antistall_div]
    cmpb  rl4,#0
    jmp   ne,fl_raw_kept
    mov   r4,[v_tq_min]
    mov   [ls_floor_raw],r4
fl_raw_kept:
    ; Fail-safe stand-down in throttle limp mode or Level-2 reaction -> leave stock v_tq_min untouched
    jb    v_mon_flags.11,fl_limp_clr
    movb  rl4,[v_thr_limp_level]
    cmpb  rl4,#0
    jmp   eq,fl_chk_any
fl_limp_clr:
    movb  [fc_act],zeros
    mov   [fi_tq],zeros
    mov   [el_tq],zeros
    mov   [lc_last],zeros
    rets
fl_chk_any:
    ; Quick check: if none of ls_on / fc_on / fi_on / el_on / ac_on is enabled, leave stock untouched
    movb  rl4,[lv_ls_on]
    cmpb  rl4,#1
    jmp   eq,fl_work
    movb  rl4,[lv_fc_on]
    cmpb  rl4,#1
    jmp   eq,fl_work
    movb  rl4,[lv_fi_on]
    cmpb  rl4,#1
    jmp   eq,fl_work
    movb  rl4,[lv_el_on]
    cmpb  rl4,#1
    jmp   eq,fl_work
    movb  rl4,[lv_ac_on]
    cmpb  rl4,#1
    jmp   eq,fl_work
    rets
fl_work:
    mov   r4,[ls_floor_raw]
    movb  rl5,[lv_ls_on]
    cmpb  rl5,#1
    jmp   ne,fl_after_ls
    ; --- Idle support addition + anti-stacking ---
    mov   r13,#0
    mov   r4,#0
    jb    v_eng_flags.3,floor_drive
    jnb   v_eng_flags.2,floor_add
    mov   r4,[ls_add]
    cmp   r4,[ls_fade]
    jmp   ugt,floor_fade
    mov   r4,[ls_fade]
floor_fade:
    sub   r4,[ls_fade]
    jmp   uc,floor_add
floor_drive:
    mov   r13,[ls_pd]
    mov   r5,[v_idle_tq_p]
    cmp   r5,#0
    jmp   sle,floor_slow
    sub   r13,r5
    jmp   sge,floor_slow
    mov   r13,#0
floor_slow:
    mov   r4,[ls_i]
    shr   r4,#4
    mov   r5,[v_idle_tq_i]
    cmp   r5,#0
    jmp   sle,floor_add
    sub   r4,r5
    jmp   sge,floor_add
    mov   r4,#0
floor_add:
    mov   [ls_add],r4
    add   r4,r13
    add   r4,[ls_floor_raw]
    jnb   v_eng_flags.3,fl_after_ls
    movb  rl5,[lv_ls_nostack]
    cmpb  rl5,#1
    jmp   ne,fl_after_ls
    mov   r12,[v_rpm]
    cmp   r12,[v_idle_target]
    jmp   ule,fl_after_ls
    sub   r12,[v_idle_target]       ; r12 = drpm above idle_target (> 0)
    push  r12
    mov   r12,[v_idle_tq_i]
    cmp   r12,#0
    jmp   sle,ns_pop_skip
    movbz r13,[v_pedal_pos]
    cmp   r13,#0
    jmp   eq,ns_pop_skip
    movbz r5,[lv_ls_ns_gain]
    mulu  r13,r5
    mov   r13,[mdl]
    cmp   r13,r12
    jmp   ule,ns_blend
    mov   r13,r12
ns_blend:
    pop   r12                       ; r12 = drpm above idle_target
    cmp   r12,#128
    jmp   nc,ns_cut                 ; >= +128 rpm above idle target -> 100% handoff
    push  r4                        ; save candidate v_tq_min across mul_shr_sat
    mov   r14,#7                    ; smooth linear blend: (cut * drpm) >> 7
    calls mul_shr_sat
    mov   r13,r4
    pop   r4
    jmp   uc,ns_cut
ns_pop_skip:
    pop   r12
    jmp   uc,fl_after_ls
ns_cut:
    mov   r12,r4
    calls sub_sat_s16
    cmp   r4,[v_tq_loss]
    jmp   sge,fl_after_ls
    mov   r4,[v_tq_loss]
fl_after_ls:
    ; --- Load catches: fan inrush + electrical dip + fast A/C lead (idle or light pedal only) ---
    push  r8
    mov   r8,r4                     ; r8 = candidate v_tq_min
    calls load_catch_calc           ; returns added torque (0..320) in r4
    mov   [lc_last],r4
    cmp   r4,#0
    jmp   eq,fl_after_lc
    mov   r12,r8
    mov   r13,r4
    calls add_sat_s16
    mov   r8,r4
fl_after_lc:
    ; --- Silky fuel-cut re-entry ramp (0-pedal in-gear return to idle only) ---
    movb  rl4,[fc_act]
    cmpb  rl4,#1
    jmp   ne,fl_commit
    jb    v_eng_flags.0,fc_stop
    jb    v_eng_flags.1,fc_stop
    jb    v_eng_flags.5,fc_stop
    jb    v_clutch_flags.7,fc_stop  ; clutch pressed -> immediate full anti-stall floor!
    movbz r4,[v_gear]
    cmp   r4,#0
    jmp   eq,fc_stop                ; neutral -> immediate full floor (no plunge delay!)
    movbz r4,[v_rpm_grad]
    cmp   r4,#128
    jmp   c,fc_grad_ok              ; 0..127 = rising/flat -> OK
    cmp   r4,#237                   ; signed -128..-19 (falling <= -608 rpm/s) -> immediate full floor!
    jmp   ule,fc_stop
fc_grad_ok:
    movbz r4,[v_pedal_pos]
    cmp   r4,#0
    jmp   ne,fc_stop                ; foot touched gas -> immediate full torque!
    mov   r4,[v_rpm]
    add   r4,#120
    cmp   r4,[v_idle_target]
    jmp   c,fc_stop                 ; emergency anti-stall -> immediate full floor!
    mov   r12,[fc_out]
    movbz r13,[lv_fc_step]
    cmp   r13,#0
    jmp   eq,fc_stop
    calls add_sat_s16               ; r4 = fc_out + fc_step
    cmp   r4,r8
    jmp   sge,fc_stop               ; reached target floor -> done!
    mov   [fc_out],r4
    mov   r8,r4
    jmp   uc,fl_commit
fc_stop:
    movb  [fc_act],zeros
fl_commit:
    mov   [v_tq_min],r8
    pop   r8
    rets

; Computes transient load catches in r4 (0..320 = 0..10.0 Nm) at 10 ms.
load_catch_calc:
    mov   r4,#0
    jb    v_eng_flags.0,lc_reset
    jb    v_eng_flags.1,lc_reset
    jnb   v_eng_flags.5,lc_go
    rets
lc_reset:
    mov   [fi_tq],zeros
    mov   [el_tq],zeros
    mov   [el_vref],zeros
    rets
lc_go:
    push  r9
    mov   r9,#0
    ; 1) Fan spin-up inrush pulse (decays smoothly over ~0.9 s)
    mov   r12,[fi_tq]
    cmp   r12,#0
    jmp   eq,lc_elec
    movb  rl4,[lv_fi_on]
    cmpb  rl4,#1
    jmp   ne,lc_fi_clr
    add   r9,r12
    mov   r4,r12
    shr   r4,#5
    cmp   r4,#0
    jmp   ne,lc_fi_sub
    mov   r4,#1
lc_fi_sub:
    sub   r12,r4
    mov   [fi_tq],r12
    jmp   uc,lc_elec
lc_fi_clr:
    mov   [fi_tq],zeros
lc_elec:
    ; 2) Sudden electrical-load catch via short-term v_ubatt dip (>= 0.4 V below slow reference)
    movb  rl4,[lv_el_on]
    cmpb  rl4,#1
    jmp   ne,lc_el_clr
    movbz r12,[v_ubatt]
    shl   r12,#8                    ; current ubatt Q8
    mov   r13,[el_vref]
    cmp   r13,#0
    jmp   ne,lc_el_filt
    mov   [el_vref],r12
    jmp   uc,lc_el_decay
lc_el_filt:
    ; Check dip: if cur + 1024 (4 counts ~ 0.4 V) < el_vref
    mov   r4,r12
    add   r4,#1024
    cmp   r4,r13
    jmp   nc,lc_el_pt1
    mov   r5,r13
    sub   r5,r12                    ; dip Q8
    shr   r5,#8                     ; dip in 0.1 V counts
    shl   r5,#4                     ; 0.5 Nm per 0.1 V dip (16 counts = 0.5 Nm)
    movbz r4,[lv_el_nm]
    shl   r4,#5                     ; cap in 1/32 Nm
    cmp   r5,r4
    jmp   ule,lc_el_cap
    mov   r5,r4
lc_el_cap:
    cmp   r5,[el_tq]
    jmp   ule,lc_el_pt1
    mov   [el_tq],r5
lc_el_pt1:
    ; Slow PT1 update of el_vref (tau ~1.28 s)
    mov   r4,r12
    sub   r4,r13
    ashr  r4,#7
    add   r13,r4
    mov   [el_vref],r13
lc_el_decay:
    mov   r12,[el_tq]
    cmp   r12,#0
    jmp   eq,lc_ac
    add   r9,r12
    mov   r4,r12
    shr   r4,#5
    cmp   r4,#0
    jmp   ne,lc_el_sub
    mov   r4,#1
lc_el_sub:
    sub   r12,r4
    mov   [el_tq],r12
    jmp   uc,lc_ac
lc_el_clr:
    mov   [el_tq],zeros
    mov   [el_vref],zeros
lc_ac:
    ; 3) Fast A/C compressor load catch (eliminates 1.28 s filter lag in v_tq_loss_f)
    movb  rl4,[lv_ac_on]
    cmpb  rl4,#1
    jmp   ne,lc_gate
    mov   r12,[v_ac_torque]
    cmp   r12,#0
    jmp   sge,lc_gate               ; A/C torque is negative when compressor pulls load
    neg   r12                       ; r12 = |v_ac_torque| > 0
    mov   r4,[v_tq_loss_f]
    mov   r5,[v_tq_loss]
    cmp   r4,r5
    jmp   sle,lc_gate               ; slow loss already caught up
    sub   r4,r5                     ; r4 = uncompensated lag deficit (> 0)
    cmp   r4,r12
    jmp   ule,lc_ac_cap
    mov   r4,r12
lc_ac_cap:
    movbz r5,[lv_ac_cap]
    shl   r5,#5
    cmp   r4,r5
    jmp   ule,lc_ac_add
    mov   r4,r5
lc_ac_add:
    add   r9,r4
lc_gate:
    ; Apply only at idle or light pedal (< 10%), hard-capped at 320 (10.0 Nm) for huge L2 margin
    jb    v_eng_flags.2,lc_cap_out
    jnb   v_eng_flags.3,lc_pop_zero
    movbz r4,[v_pedal_pos]
    cmp   r4,#25
    jmp   nc,lc_pop_zero
lc_cap_out:
    cmp   r9,#320
    jmp   ule,lc_out_ok
    mov   r9,#320
lc_out_ok:
    mov   r4,r9
    pop   r9
    rets
lc_pop_zero:
    mov   r4,#0
    pop   r9
    rets

; Hook 0xCE732 (idle_i_ctrl, 20 ms): freeze negative idle-I integration while coasting above idle target.
idle_i_freeze:
    calls pub_lv_ensure
    push  r8
    push  r9
    mov   r8,[v_idle_tq_i]
    mov   r9,[v_idle_i_acc_lo]
    calls idle_i_ctrl
    movb  rl4,[lv_iz_on]
    cmpb  rl4,#1
    jmp   ne,iz_done
    movb  rl4,[v_idle_i_state]
    cmpb  rl4,#1
    jmp   ne,iz_done                ; only while actively integrating
    movbz r4,[v_vehicle_speed]
    cmp   r4,#3
    jmp   ule,iz_done               ; parked/creeping <= 3 km/h: allow normal downward integration
    movbz r12,[lv_iz_band]
    mov   r13,#10
    mulu  r12,r13
    mov   r12,[mdl]
    add   r12,[v_idle_target]       ; threshold = idle_target + iz_band*10
    cmp   r12,[v_rpm]
    jmp   nc,iz_done                ; rpm <= threshold: allow normal downward integration
    mov   r4,[v_idle_tq_i]
    cmp   r4,r8
    jmp   sge,iz_done               ; moving up or unchanged: keep it
    cmp   r4,#0
    jmp   sge,iz_done               ; still >= 0 Nm: allow positive idle-I to unwind cleanly back to 0!
    cmp   r8,#0
    jmp   slt,iz_restore            ; was already negative: hold previous value
    mov   [v_idle_tq_i],zeros       ; crossed from >= 0 into negative: stop cleanly at 0 Nm
    mov   [v_idle_i_acc],zeros
    mov   [v_idle_i_acc_lo],zeros
    jmp   uc,iz_done
iz_restore:
    mov   [v_idle_tq_i],r8          ; tried to wind further negative while coasting -> freeze!
    mov   [v_idle_i_acc],r8
    mov   [v_idle_i_acc_lo],r9
iz_done:
    pop   r9
    pop   r8
    rets
""")

COLD_GLIDE_AND_OIL = Patch(
    "cold_glide_and_oil",
    ((0xCFABE, "da0af442", "oil_temp_koeo_fix"), (0xCE712, "da0cb87e", "cold_idle_glide")),
    items=(
        Item("cg_on", 0x8E, "b", 0xFF, "1 = gentle cold-only post-start high-idle glide"),
        Item("cg_rpm", 0x8F, "b", 0, "extra idle RPM right after cold start (160 = +160 rpm)"),
        Item("cg_sec", 0x90, "b", 0, "glide duration in seconds (20 = 20 s)"),
        Item("cg_ect", 0x91, "b", 0, "max coolant temp raw for cold glide (124 = 45 C)"),
        Item("oi_on", 0x92, "b", 0xFF, "1 = freeze modelled oil temp while KOEO (fixes stock KOEO cooling bug)"),
    ),
    source="""
; 1 s task 0x6C (cool_oil_temp_task_1s @ 0xCFABE):
; 1) Tracks pp_idle_s (seconds since fuel pump was last ON) for delayed crank pre-prime.
; 2) If oi_on == 1 and engine stopped (KOEO), leaves v_oil_temp_q8 untouched instead of cooling it to ambient.
oil_temp_koeo_fix:
    calls pub_lv_ensure
    jb    v_out_cmd_flags.14,oi_pump_on
    mov   r4,[pp_idle_s]
    cmp   r4,#60000
    jmp   nc,oi_chk
    add   r4,#1
    mov   [pp_idle_s],r4
    jmp   uc,oi_chk
oi_pump_on:
    mov   r4,[pp_wait]
    cmp   r4,#0
    jmp   ne,oi_chk                 ; delayed pre-prime in progress: let pp_tick clear pp_idle_s when full wait ends
    mov   [pp_idle_s],zeros
oi_chk:
    movb  rl4,[lv_oi_on]
    cmpb  rl4,#1
    jmp   ne,oi_stock
    jnb   v_eng_flags.0,oi_stock    ; engine running -> normal oil thermal model
    mov   r4,r12                    ; KOEO -> keep v_oil_temp_q8 unchanged
    rets
oi_stock:
    calls add_u16_s16_sat_u16
    rets

; 10 ms task 0x80 (tq_task_80_idle_tgt @ 0xCE712): gentle cold-only post-start high-idle glide.
; Strictly capped at 1150 rpm (safely below Level-2's 1216 rpm idle ceiling) and 0 on warm starts.
cold_idle_glide:
    calls idle_target_rpm
    calls pub_lv_ensure
    movb  rl4,[lv_cg_on]
    cmpb  rl4,#1
    jmp   ne,cg_done
    jb    v_mon_flags.11,cg_off
    movb  rl4,[v_thr_limp_level]
    cmpb  rl4,#0
    jmp   ne,cg_off
    jb    v_eng_flags.0,cg_arm
    jb    v_eng_flags.1,cg_arm
    mov   r12,[cs_tmr]
    cmp   r12,#0
    jmp   eq,cg_done
    cmp   r12,#0xffff
    jmp   ne,cg_run
    ; First running tick after crank: arm glide ONLY if cold (v_ect < cg_ect)
    movbz r4,[v_ect]
    movbz r5,[cg_ect]
    cmp   r4,r5
    jmp   nc,cg_off
    movbz r4,[lv_cg_sec]
    cmp   r4,#0
    jmp   eq,cg_off
    movbz r5,[lv_cg_rpm]
    cmp   r5,#0
    jmp   eq,cg_off
    mov   r13,#100
    mulu  r4,r13
    mov   r12,[mdl]
    mov   [cs_tmr],r12
cg_run:
    sub   r12,#1
    mov   [cs_tmr],r12
    cmp   r12,#0
    jmp   eq,cg_done
    ; add_rpm = lv_cg_rpm * (cs_tmr >> 4) / (lv_cg_sec * 100 >> 4)  (fits u16 cleanly: <= 250*250 = 62500)
    movbz r4,[lv_cg_sec]
    mov   r5,#100
    mulu  r4,r5
    mov   r13,[mdl]
    shr   r13,#4
    cmp   r13,#0
    jmp   eq,cg_off
    shr   r12,#4
    movbz r4,[lv_cg_rpm]
    mulu  r12,r4
    divu  r13
    mov   r4,[mdl]                  ; r4 = extra RPM
    cmp   r4,#0
    jmp   eq,cg_done
    add   r4,[v_idle_target]
    cmp   r4,#1150                  ; hard cap safely below Level-2 1216 rpm limit
    jmp   ule,cg_set
    mov   r4,#1150
cg_set:
    cmp   r4,[v_idle_target]
    jmp   ule,cg_done
    mov   [v_idle_target],r4
    mov   r12,[v_rpm]
    mov   r13,r4
    shl   r13,#3
    calls div_shl16_rnd_sat
    mov   [v_rpm_idle_ratio],r4
    rets
cg_arm:
    mov   r4,#0xffff
    mov   [cs_tmr],r4
    rets
cg_off:
    mov   [cs_tmr],zeros
cg_done:
    rets
""")

CRUISE_PLUS = Patch(
    "cruise_plus",
    ((0xB3396, "da0bd235", "cru_cancel_wrap"), (0xB339A, "da0b9c37", "cru_dev_wrap"),
     (0xB3454, "da0bd23e", "cru_sm_wrap"), (0xB3486, "da0bd23e", "cru_sm_wrap"),
     (0xCE742, "da0d2022", "pub_cruise_maxsel")),
    items=(
        Item("cr_sh_on", 0x93, "b", 0xFF, "1 = keep cruise armed across quick manual gear shifts (pauses torque immediately)"),
        Item("cr_cl_max", 0x94, "w", 0, "max clutch hold before cruise cancels, 10 ms (350 = 3.5 s)"),
        Item("cr_so_on", 0x96, "b", 0xFF, "1 = smooth glide-off on stalk Cancel (brake always cuts instantaneously)"),
        Item("cr_sm_on", 0x97, "b", 0xFF, "1 = smooth 100 ms cruise demand steps at 10 ms"),
        Item("cr_so_rate", 0x98, "b", 0, "stalk Cancel glide-off step x8 per 10 ms (25 = 200 counts/10 ms)"),
    ),
    source="""
; Hook 0xB3396 (cru_cancel_conditions, 10 ms): allows quick manual gear shifts without dropping cruise.
; cr_cl_hold encoding: 0 = normal, 1 = clutch pressed during shift window, 2..51 = 500 ms post-release ratio settle.
; Brake, fault, speed < 25 km/h, or clutch held > lv_cr_cl_max always cancel immediately.
cru_cancel_wrap:
    calls pub_lv_ensure
    movb  rl4,[lv_cr_sh_on]
    cmpb  rl4,#1
    jmp   ne,ccw_stock
    movb  rl4,[v_trans_mode]
    cmpb  rl4,#0
    jmp   ne,ccw_stock
    jnb   v_cru_flags.14,ccw_not_active
    jnb   v_clutch_flags.7,ccw_clutch_up
    ; Clutch pressed while cruise active: verify no brake, speed >= 25 km/h, and within time limit
    jb    v_clutch_flags.8,ccw_abort
    jb    v_clutch_flags.9,ccw_abort
    mov   r4,[v_veh_speed_f]
    cmp   r4,#3200                  ; 25 km/h * 128
    jmp   c,ccw_abort
    mov   r4,[cr_cl_tmr]
    cmp   r4,[lv_cr_cl_max]
    jmp   nc,ccw_abort
    add   r4,#1
    mov   [cr_cl_tmr],r4
    bclr  v_clutch_flags.7          ; temporarily mask clutch bit for cru_cancel_conditions only
    calls cru_cancel_conditions
    bset  v_clutch_flags.7
    jb    v_cru_flags.8,ccw_clr     ; another cancel condition fired -> clear hold
    movb  rl4,#1
    movb  [cr_cl_hold],rl4
    bset  v_cru_flags.15            ; prevent cruise PI integral from winding up while clutch is down
    rets
ccw_clutch_up:
    movb  rl4,[cr_cl_hold]
    cmpb  rl4,#1
    jmp   ne,ccw_clr_stock
    movb  rl4,#51                   ; 500 ms post-release ratio settle window (51..2 -> 0, never hits 1)
    movb  [cr_cl_hold],rl4
    mov   [cr_cl_tmr],zeros
    mov   [cr_dmd_f],zeros          ; ramp torque smoothly back in for the new gear
    mov   [v_cru_demand],zeros      ; drop stale demand during the 0-90 ms before 100 ms PI re-seeds
    bset  v_cru_flags.15            ; re-init cruise integral cleanly for the new gear
    jmp   uc,ccw_stock
ccw_not_active:
    movb  [cr_cl_hold],zeros
    mov   [cr_cl_tmr],zeros
    calls cru_cancel_conditions
    rets
ccw_abort:
    movb  [cr_cl_hold],zeros        ; keep cr_cl_tmr saturated while clutch stays pressed!
ccw_stock:
    calls cru_cancel_conditions
    rets
ccw_clr_stock:
    mov   [cr_cl_tmr],zeros
    calls cru_cancel_conditions
    rets
ccw_clr:
    movb  [cr_cl_hold],zeros
    mov   [cr_cl_tmr],zeros
    rets

; Hook 0xB339A (cru_deviation_cancel, 10 ms): keeps cruise alive across manual gear shifts by:
; (1) ignoring neutral/gear<2 while clutch is down (cr_cl_hold == 1) and transient gear==0 for 200 ms after release
;     (shifting into 1st gear ALWAYS cancels immediately on release!),
; (2) re-latching v_cru_ratio_engaged to the new gear's rpm/speed ratio across the shift and 500 ms settle window,
; while keeping ubatt, overspeed, underspeed, and brake/fault checks 100% live.
cru_dev_wrap:
    calls pub_lv_ensure
    movb  rl4,[lv_cr_sh_on]
    cmpb  rl4,#1
    jmp   ne,cdw_stock
    movb  rl4,[v_trans_mode]
    cmpb  rl4,#0
    jmp   ne,cdw_stock
    jnb   v_cru_flags.14,cdw_clr_stock
    jb    v_clutch_flags.8,cdw_clr_stock
    jb    v_clutch_flags.9,cdw_clr_stock
    movbz r4,[cr_cl_hold]
    cmp   r4,#0
    jmp   eq,cdw_stock
    push  r8
    push  r9
    movbz r8,[v_gear]               ; save real v_gear
    movbz r9,[v_trans_mode]         ; save real v_trans_mode (0)
    cmp   r4,#1
    jmp   eq,cdw_clutch_down
    ; Post-release settle (cr_cl_hold = 51..2 -> decrement, mapping 1 -> 0)
    sub   r4,#1
    cmp   r4,#1
    jmp   ugt,cdw_rel_store
    mov   r4,#0
cdw_rel_store:
    movb  [cr_cl_hold],rl4
    cmp   r4,#31                    ; first ~200 ms after clutch release: tolerate transient gear==0 (NOT gear==1!)
    jmp   c,cdw_run_masked
    cmp   r8,#0
    jmp   ne,cdw_run_masked
    movb  rl4,#2
    movb  [v_gear],rl4
    jmp   uc,cdw_run_masked
cdw_clutch_down:
    cmp   r8,#2
    jmp   nc,cdw_run_masked
    movb  rl4,#2                    ; while clutch is pressed in shift window, don't trip gear < 2
    movb  [v_gear],rl4
cdw_run_masked:
    movb  rl4,#1                    ; Easytronic mode inside cru_deviation_cancel skips manual ratio-dev check only
    movb  [v_trans_mode],rl4
    calls cru_deviation_cancel
    mov   r4,r9
    movb  [v_trans_mode],rl4
    mov   r4,r8
    movb  [v_gear],rl4
    mov   r4,[v_cru_rpm_speed_ratio]
    mov   [v_cru_ratio_engaged],r4  ; latch live ratio so new gear matches cleanly once settle ends
    pop   r9
    pop   r8
    rets
cdw_clr_stock:
    movb  [cr_cl_hold],zeros
cdw_stock:
    calls cru_deviation_cancel
    rets

; Hook 0xB3454 / 0xB3486 (cru_state_machine): detect clean stalk Cancel (cmd == 1 ONLY, no brake/fault/deviation suspend)
; to arm smooth glide-off. Hardware cancels (FD3C.8) and safety suspends (cmd == 2 / FD3C.9) ALWAYS cut immediately.
cru_sm_wrap:
    calls pub_lv_ensure
    movb  rl4,[lv_cr_so_on]
    cmpb  rl4,#1
    jmp   ne,csm_call
    jnb   v_cru_flags.14,csm_call
    jb    v_cru_flags.8,csm_call    ; hardware/brake/clutch/fault cancel -> never glide!
    jb    v_cru_flags.9,csm_call    ; overspeed/underspeed/ubatt/ratio/gear suspend -> never glide!
    jb    v_clutch_flags.8,csm_call
    jb    v_clutch_flags.9,csm_call
    movb  rl4,[v_cru_cmd]
    cmpb  rl4,#1                    ; stalk Cancel ONLY (never cmd == 2 suspend!)
    jmp   ne,csm_call
    mov   r4,[cr_dmd_f]
    cmp   r4,#0
    jmp   eq,csm_call
    movb  rl4,#1
    movb  [cr_soft_off],rl4
csm_call:
    calls cru_state_machine
    rets

; Hook 0xCE742 (and called from pedal_10ms_odd at 10 ms):
; 1) Drops cruise torque to 0 immediately during clutch shift (kills rev blip).
; 2) Smooths 100 ms cruise demand steps at 10 ms (lv_cr_sm_on).
; 3) Glides cruise torque smoothly to 0 on stalk Cancel (lv_cr_so_on), while Brake/Fault cuts instantaneously.
pub_cruise_maxsel:
    calls pub_lv_ensure
    ; If all three cruise enhancements are off, run stock untouched
    movb  rl4,[lv_cr_sh_on]
    cmpb  rl4,#1
    jmp   eq,cm_run
    movb  rl4,[lv_cr_so_on]
    cmpb  rl4,#1
    jmp   eq,cm_run
    movb  rl4,[lv_cr_sm_on]
    cmpb  rl4,#1
    jmp   eq,cm_run
    calls tq_cruise_maxsel
    rets
cm_run:
    ; Hard safety cut on brake, cruise fault, limp mode, Level-2 reaction, or stopped/crank/fuelcut
    jb    v_clutch_flags.8,cm_hard_zero
    jb    v_clutch_flags.9,cm_hard_zero
    jb    v_cru_flags.6,cm_hard_zero
    jb    v_cru_flags.7,cm_hard_zero
    jb    v_mon_flags.11,cm_hard_zero
    movb  rl4,[v_thr_limp_level]
    cmpb  rl4,#0
    jmp   ne,cm_hard_zero
    jb    v_eng_flags.0,cm_hard_zero
    jb    v_eng_flags.1,cm_hard_zero
    jb    v_eng_flags.5,cm_hard_zero
    ; Clutch shift pause: kill cruise torque right away while keeping cruise armed!
    movb  rl4,[cr_cl_hold]
    cmpb  rl4,#1
    jmp   ne,cm_chk_act
    mov   [cr_dmd_f],zeros
    movb  [cr_soft_off],zeros
    mov   r4,[v_cru_demand]
    push  r4
    mov   [v_cru_demand],zeros
    calls tq_cruise_maxsel
    pop   r4
    mov   [v_cru_demand],r4
    rets
cm_hard_zero:
    movb  rl4,[cr_soft_off]
    cmpb  rl4,#1
    jmp   ne,cm_hz_clr
    mov   [v_cru_demand],zeros      ; end of glide-off or brake/clutch/fault cut -> zero v_cru_demand immediately
cm_hz_clr:
    mov   [cr_dmd_f],zeros
    movb  [cr_soft_off],zeros
    calls tq_cruise_maxsel
    rets
cm_chk_act:
    jnb   v_cru_flags.14,cm_inactive
    movb  [cr_soft_off],zeros
    mov   r12,[v_cru_demand]
    movb  rl4,[lv_cr_sm_on]
    cmpb  rl4,#1
    jmp   ne,cm_use_raw
    mov   r13,[cr_dmd_f]
    cmp   r12,r13
    jmp   eq,cm_swap
    mov   r4,r12
    sub   r4,r13
    ashr  r4,#3                     ; tau ~80 ms at 10 ms step
    cmp   r4,#0
    jmp   ne,cm_step_ok
    cmp   r12,r13
    jmp   ugt,cm_p1
    mov   r4,#0xffff                ; -1
    jmp   uc,cm_step_ok
cm_p1:
    mov   r4,#1
cm_step_ok:
    add   r13,r4
    mov   [cr_dmd_f],r13
    jmp   uc,cm_swap
cm_use_raw:
    mov   [cr_dmd_f],r12
cm_swap:
    mov   r4,[v_cru_demand]
    push  r4
    mov   r12,[cr_dmd_f]
    mov   [v_cru_demand],r12
    calls tq_cruise_maxsel
    pop   r4
    mov   [v_cru_demand],r4
    rets
cm_inactive:
    movb  rl4,[lv_cr_so_on]
    cmpb  rl4,#1
    jmp   ne,cm_hard_zero
    movb  rl4,[cr_soft_off]
    cmpb  rl4,#1
    jmp   ne,cm_hard_zero
    ; Manual transmission: pressing the clutch during Cancel glide-off cuts torque immediately (no rev flare)
    movb  rl4,[v_trans_mode]
    cmpb  rl4,#0
    jmp   ne,cm_so_step
    jb    v_clutch_flags.7,cm_hard_zero
cm_so_step:
    mov   r12,[cr_dmd_f]
    movbz r13,[lv_cr_so_rate]
    shl   r13,#3
    movb  rl4,[lv_p10_on]
    cmpb  rl4,#1
    jmp   eq,cm_so_rate_ok
    shl   r13,#1                    ; 20 ms rate when p10_on != 1 -> keep same glide-off time per second
cm_so_rate_ok:
    cmp   r13,#0
    jmp   eq,cm_hard_zero
    cmp   r12,r13
    jmp   ule,cm_hard_zero
    sub   r12,r13
    mov   [cr_dmd_f],r12
    ; Keep v_cru_demand tracking cr_dmd_f while gliding off so Level-2 mon_cruise_check (0a605e) sees the
    ; smooth ramp-down inside its 3.4 s post-cancel hold (c_mon_cruise_hold) instead of seeing 0 and faulting.
    mov   [v_cru_demand],r12
    bset  v_cru_flags.14
    calls tq_cruise_maxsel
    bclr  v_cru_flags.14
    rets
""")

PEDAL_FINE_10MS = Patch(
    "pedal_fine_10ms",
    ((0xCE728, "da0cc84c", "pedal_10ms_odd"), (0xCE73E, "da0d1408", "pedal_demand_fine")),
    items=(
        Item("p10_on", 0x5E, "b", 0xFF, "1 = run pedal-to-torque at 10 ms (Ford SIM29 rate), keeping 20 ms blend/filter timing"),
        Item("pf_on", 0x5F, "b", 0xFF, "1 = 4x finer 10-bit pedal interpolation in bottom travel + soft 0->1 exit"),
        Item("pf_max", 0x60, "b", 0, "highest v_pedal_pos count (0..255) for 4x fine interpolation"),
    ),
    source="""
; Odd 10 ms pass of task 0x81: keep air_upstream_pres, then update pedal demand + cruise maxsel + torque target
; without double-stepping the slow blends (Sport, standstill, pedal RPM filters).
pedal_10ms_odd:
    calls air_upstream_pres
    calls pub_lv_ensure
    movb  rl4,[lv_p10_on]
    cmpb  rl4,#1
    jmp   ne,p10_done
    mov   r4,[v_sport_blend]
    push  r4
    mov   r4,[v_standstill_blend]
    push  r4
    mov   r4,[v_rpm_f_ped_a]
    push  r4
    mov   r4,[v_rpm_f_ped_b]
    push  r4
    calls pedal_demand_fine
    pop   r4
    mov   [v_rpm_f_ped_b],r4
    pop   r4
    mov   [v_rpm_f_ped_a],r4
    pop   r4
    mov   [v_standstill_blend],r4
    pop   r4
    mov   [v_sport_blend],r4
    calls pub_cruise_maxsel
    calls tq_target_from_demand
p10_done:
    rets

; Even/odd call of tq_pedal_demand: when 0 < v_pedal_pos <= lv_pf_max and no pedal fault, interpolate smoothly between
; d(p-1) and d(p) in 1/4-count steps using raw 10-bit pedal ADC 0xE44A. Always <= d(p) -> guaranteed Level-2 safe.
pedal_demand_fine:
    calls tq_pedal_demand
    calls pub_lv_ensure
    movb  rl4,[lv_pf_on]
    cmpb  rl4,#1
    jmp   ne,pf_early
    jb    v_ped_flt_flags.9,pf_early
    jb    v_ped_flt_flags.10,pf_early
    jb    v_ped_flt_flags.11,pf_early
    jb    v_limp_flags.8,pf_early
    movbz r12,[v_pedal_pos]
    cmp   r12,#0
    jmp   eq,pf_early
    movbz r13,[lv_pf_max]
    cmp   r12,r13
    jmp   ule,pf_go
pf_early:
    rets
pf_go:
    push  r8
    push  r9
    movbz r8,[c_ped1_min_u8]
    shl   r8,#2
    movbz r4,[c_ped1_dead]
    add   r8,r4                     ; r8 = lo ADC
    mov   r9,[v_pedal1_full]
    cmp   r9,r8
    jmp   ule,pf_pop_early
    sub   r9,r8                     ; r9 = span (> 0)
    mov   r4,[v_pedal1_hyst]
    cmp   r4,r8
    jmp   ule,pf_pop_early
    sub   r4,r8                     ; r4 = num = adc - lo
    cmp   r4,#250
    jmp   ugt,pf_pop_early          ; safety guard: num*256 + (span>>1) <= 64512 fits u16
    shl   r4,#8
    mov   r13,r9
    shr   r13,#1
    add   r4,r13                    ; stock 0a44e6 rounds to nearest p -> bucket spans [p-0.5, p+0.5)
    mulu  r12,r9                    ; mdl = p * span
    mov   r13,[mdl]
    cmp   r4,r13
    jmp   c,pf_zero_rem
    sub   r4,r13                    ; r4 = rem = num*256 + span/2 - p*span  (0..span-1)
    jmp   uc,pf_got_rem
pf_zero_rem:
    mov   r4,#0
pf_got_rem:
    cmp   r4,r9
    jmp   nc,pf_pop_early
    shl   r4,#2
    mov   [mdl],r4
    divu  r9                        ; mdl = frac (0..3)
    mov   r8,[mdl]
    add   r8,#1                     ; r8 = weight (1..4)
    cmp   r8,#4
    jmp   c,pf_interp
pf_pop_early:
    pop   r9
    pop   r8
    rets
pf_interp:
    mov   r4,[v_pedal_demand]
    mov   [pf_dhi],r4
    mov   r4,[v_sport_blend]
    push  r4
    mov   r4,[v_standstill_blend]
    push  r4
    mov   r4,[v_rpm_f_ped_a]
    push  r4
    mov   r4,[v_rpm_f_ped_b]
    push  r4
    push  r12
    push  r8
    sub   r12,#1
    mov   r4,r12
    movb  [v_pedal_pos],rl4
    calls tq_pedal_demand
    mov   r9,[v_pedal_demand]
    pop   r8
    pop   r12
    mov   r4,r12
    movb  [v_pedal_pos],rl4
    pop   r4
    mov   [v_rpm_f_ped_b],r4
    pop   r4
    mov   [v_rpm_f_ped_a],r4
    pop   r4
    mov   [v_standstill_blend],r4
    pop   r4
    mov   [v_sport_blend],r4
    mov   r4,[pf_dhi]
    cmp   r4,r9
    jmp   ule,pf_restore_hi
    sub   r4,r9
    cmp   r4,#16383
    jmp   ule,pf_mul_ok
    shr   r4,#2
    mulu  r4,r8
    mov   r4,[mdl]
    add   r4,r9
    mov   [v_pedal_demand],r4
    jmp   uc,pf_pop
pf_mul_ok:
    mulu  r4,r8
    mov   r4,[mdl]
    shr   r4,#2
    add   r4,r9
    mov   [v_pedal_demand],r4
    jmp   uc,pf_pop
pf_restore_hi:
    mov   [v_pedal_demand],r4
pf_pop:
    pop   r9
    pop   r8
    rets
""")

SCURVE_AND_RESERVE = Patch(
    "scurve_and_reserve",
    ((0xCE794, "da0d3815", "scurve_damping"), (0xAB6BA, "42f8eee4", "reserve_inject")),
    items=(
        Item("sc_on", 0x61, "b", 0xFF, "1 = jerk-limited S-curve + soft zero-torque lash crossing (gears 1-5, neutral untouched)"),
        Item("sc_band", 0x62, "w", 0, "half-width around 0 Nm for soft lash crossing, 1/32 Nm (192 = +-6 Nm)"),
        Item("sc_min", 0x64, "b", 0, "step scale at 0 Nm, /256 (112 = 44%)"),
        Item("sc_jerk", 0x65, "b", 0, "max change in 10 ms torque step, 1/32 Nm (28 = 0.875 Nm/10 ms)"),
        Item("dr_on", 0x66, "b", 0xFF, "1 = Ford SIM29 C1 Damping Air Reserve (pre-fills air while spark holds smooth ramp)"),
        Item("dr_rpm", 0x67, "axis", None, "rpm / 32, 8 points"),
        Item("dr_cap", 0x70, "bytes", None, "max damping air reserve, whole Nm (x32 counts)"),
        Item("dr_scale", 0xA1, "b", 0, "global scale on dr_cap, /32 (32 = 1.0x, live-tunable via $3D)"),
        Item("ls_res_max", 0x7A, "w", 0, "instant spark-backed low-RPM anti-stall cushion, 1/32 Nm (192 = 6 Nm, 0 = off)"),
        Item("ls_res_rpm", 0x7C, "w", 0, "RPM where low-RPM spark cushion fades to 0"),
        Item("ls_res_ped", 0x7E, "b", 0, "pedal count where low-RPM spark cushion fades to 0"),
    ),
    source="""
; Wraps tq_loadchange_damping (0d1538): rounds corners (jerk limit) and softens the 0 Nm lash crossing in gears 1-5.
scurve_damping:
    calls pub_lv_ensure
    push  r8
    push  r9
    mov   r8,[v_tq_damped]
    calls tq_loadchange_damping
    movb  rl4,[lv_sc_on]
    cmpb  rl4,#1
    jmp   ne,sc_early_exit
    jb    v_eng_flags.0,sc_early_clr
    jb    v_eng_flags.1,sc_early_clr
    jb    v_eng_flags.5,sc_early_clr
    jb    v_mon_flags.11,sc_early_clr
    movb  rl4,[v_thr_limp_level]
    cmpb  rl4,#0
    jmp   ne,sc_early_clr
    movbz r4,[v_gear]
    cmp   r4,#0
    jmp   ne,sc_run                 ; neutral / clutch-in: keep stock-fast g0 ramps
sc_early_clr:
    mov   [sc_step],zeros
sc_early_exit:
    pop   r9
    pop   r8
    rets
sc_run:
    mov   r12,[v_tq_damped]
    mov   r13,r8
    calls sub_sat_s16
    mov   r9,r4
    cmp   r9,#0
    jmp   eq,sc_early_clr
    ; Never move torque AWAY from live v_tq_target (stock 0d1538 averages target with target_prev for 1 tick,
    ; which can produce a 1-tick positive step on the tick you lift off, or negative on stab).
    mov   r4,[v_tq_target]
    cmp   r9,#0
    jmp   slt,sc_chk_tgt_neg
    cmp   r4,r8
    jmp   sge,sc_dir_ok
    mov   r12,#0
    jmp   uc,sc_apply
sc_chk_tgt_neg:
    cmp   r4,r8
    jmp   sle,sc_dir_ok
    mov   r12,#0
    jmp   uc,sc_apply
sc_dir_ok:
    mov   r12,r8
    cmp   r12,#0
    jmp   sge,sc_abs_ok
    neg   r12
sc_abs_ok:
    mov   r13,[lv_sc_band]
    cmp   r13,#0
    jmp   eq,sc_no_band
    cmp   r12,r13
    jmp   nc,sc_no_band
    movbz r4,[lv_sc_min]
    mov   r5,#256
    sub   r5,r4
    mulu  r5,r12
    divu  r13
    add   r4,[mdl]
    mov   r12,r9
    cmp   r12,#0
    jmp   sge,sc_pos_mag
    neg   r12
sc_pos_mag:
    mov   r13,r4
    mov   r14,#8
    calls mul_shr_sat               ; 32-bit intermediate saturating (|raw_step| * scale) >> 8: zero overflow possible
    mov   r12,r4
    cmp   r12,#0
    jmp   ne,sc_mag_nz
    mov   r12,#1
sc_mag_nz:
    cmp   r9,#0
    jmp   sge,sc_got_step
    neg   r12
    jmp   uc,sc_got_step
sc_no_band:
    mov   r12,r9
sc_got_step:
    movbz r13,[lv_sc_jerk]
    cmp   r13,#0
    jmp   eq,sc_apply
    mov   r4,[sc_step]
    ; Reset previous step to 0 on direction reversal so abrupt lift-off never keeps accelerating
    ; (and brisk tip-in from engine braking never dips further negative first).
    cmp   r9,#0
    jmp   slt,sc_chk_rev_neg
    cmp   r4,#0
    jmp   sge,sc_jerk_lim
    mov   r4,#0
    jmp   uc,sc_jerk_lim
sc_chk_rev_neg:
    cmp   r4,#0
    jmp   sle,sc_jerk_lim
    mov   r4,#0
sc_jerk_lim:
    mov   r5,r4
    add   r5,r13
    cmp   r12,r5
    jmp   sle,sc_hi_ok
    mov   r12,r5
sc_hi_ok:
    mov   r5,r4
    sub   r5,r13
    cmp   r12,r5
    jmp   sge,sc_lo_ok
    mov   r12,r5
sc_lo_ok:
    cmp   r9,#0
    jmp   slt,sc_neg_clamp
    cmp   r12,r9
    jmp   sle,sc_apply
    mov   r12,r9
    jmp   uc,sc_apply
sc_neg_clamp:
    cmp   r12,r9
    jmp   sge,sc_apply
    mov   r12,r9
sc_apply:
    mov   [sc_step],r12
    mov   r13,r8
    calls add_sat_s16
    mov   [v_tq_damped],r4
    mov   [v_tq_damped_prev],r4
    mov   r13,r4
    mov   r12,[v_tq_loss]
    cmp   r12,#0
    jmp   sge,sc_loss_pos
    neg   r12
sc_loss_pos:
    calls add_u16_s16_sat
    cmp   r4,#0
    jmp   sgt,sc_ind_ok
    mov   r4,#0
sc_ind_ok:
    mov   [v_tq_ind_req],r4
    mov   r12,[v_tq_target]
    mov   r13,[v_tq_damped]
    calls sub_sat_s16
    cmp   r4,#0
    jmp   sgt,sc_lag_ok
    mov   r4,#0
sc_lag_ok:
    mov   [v_tq_damp_lag],r4
    pop   r9
    pop   r8
    rets

; Hook inside tq_air_req_reserve (0ab6ba): injects Ford SIM29 C1 Damping Air Reserve and Low-RPM Anti-Stall Spark Cushion.
reserve_inject:
    push  r4
    push  r5
    push  r12
    push  r13
    push  r14
    calls pub_lv_ensure
    jb    v_eng_flags.0,res_done
    jb    v_eng_flags.1,res_done
    jb    v_eng_flags.5,res_done
    jnb   v_eng_flags.3,res_done
    jb    v_mon_flags.11,res_done
    movb  rl4,[v_thr_limp_level]
    cmpb  rl4,#0
    jmp   ne,res_done
    ; --- (1) Ford SIM29 C1 Damping Air Reserve (scaled by lv_dr_scale / 32) ---
    movb  rl4,[lv_dr_on]
    cmpb  rl4,#1
    jmp   ne,res_ls
    mov   r5,[v_tq_damp_lag]
    cmp   r5,#0
    jmp   sle,res_ls
    mov   r12,#dr_rpm_ofs
    mov   r13,#page
    movbz r14,[v_rpm32]
    calls axis_a_u8
    mov   r12,#dr_cap_ofs
    mov   r13,#page
    calls split1d_u8                ; rl4 = cap in whole Nm (library clobbers r5!)
    movbz r4,rl4
    movbz r13,[lv_dr_scale]
    mulu  r4,r13                    ; cap_nm * scale (32 = 1.0x -> directly in 1/32 Nm!)
    mov   r4,[mdl]
    mov   r5,[v_tq_damp_lag]
    cmp   r5,r4
    jmp   sle,res_dr_cmp
    mov   r5,r4
res_dr_cmp:
    cmp   r5,r8
    jmp   sle,res_ls
    mov   r8,r5
    ; --- (2) Instant low-RPM anti-stall spark cushion ---
res_ls:
    movb  rl4,[lv_ls_on]
    cmpb  rl4,#1
    jmp   ne,res_done
    mov   r12,[lv_ls_res_max]
    cmp   r12,#0
    jmp   eq,res_done
    movbz r13,[v_pedal_pos]
    movbz r14,[lv_ls_res_ped]
    cmp   r13,r14
    jmp   nc,res_done
    mov   r4,[lv_ls_res_rpm]
    mov   r5,[v_rpm]
    cmp   r5,r4
    jmp   nc,res_done
    sub   r4,r5
    cmp   r4,#400
    jmp   ule,res_drpm_ok
    mov   r4,#400
res_drpm_ok:
    shr   r12,#2
    mulu  r12,r4
    mov   r4,#100
    divu  r4
    mov   r5,[mdl]
    mov   r4,r14
    shr   r4,#1
    cmp   r4,#0
    jmp   eq,res_ls_cmp
    cmp   r13,r4
    jmp   ule,res_ls_cmp
    sub   r14,r13
    mulu  r5,r14
    divu  r4
    mov   r5,[mdl]
res_ls_cmp:
    cmp   r5,r8
    jmp   sle,res_done
    mov   r8,r5
res_done:
    pop   r14
    pop   r13
    pop   r12
    pop   r5
    pop   r4
    cmp   r8,[v_res_slot]           ; replaced instruction: sets exact flags for jmpr cc_SGT
    rets
""")

VVT_OIL_PARK = Patch(
    "vvt_oil_park", ((0xC1A32, "c2fc3dd6", "oil_cam_park"),),
    items=(
        Item("op_on", 0x7F, "b", 0xFF, "1 = Ford SIM29 C2 hot-oil exhaust cam park protection"),
        Item("op_lo", 0x80, "b", 0xFF, "low-RPM park oil temp, raw - 40 C (146 = 106 C)"),
        Item("op_hi", 0x81, "b", 0xFF, "all-RPM park oil temp, raw - 40 C (175 = 135 C)"),
        Item("op_rpm", 0x82, "b", 0, "low-RPM ceiling for op_lo, rpm / 32 (44 = 1408 rpm)"),
    ),
    source="""
; Hook 0xC1A32 (movbz r12, v_cam_ex_tgt_raw, gated by v_cam_ex_struct == 0) right BEFORE stock slew & PT1 filter:
; feeds c_cam_exh_park (171) into the factory ramp limiter when oil is too hot so entering AND exiting park ramp smoothly.
oil_cam_park:
    calls pub_lv_ensure
    movb  rl4,[lv_op_on]
    cmpb  rl4,#1
    jmp   ne,op_clr
    movbz r12,[v_oil_temp]
    movbz r13,[v_rpm32]
    movbz r4,[op_hi]
    cmp   r12,r4
    jmp   nc,op_set
    movbz r4,[op_lo]
    cmp   r12,r4
    jmp   c,op_chk_off
    movbz r5,[op_rpm]
    cmp   r13,r5
    jmp   ule,op_set
op_chk_off:
    movb  rl4,[op_act]
    cmpb  rl4,#1
    jmp   ne,op_exit
    movbz r4,[op_hi]
    sub   r4,#3
    cmp   r12,r4
    jmp   nc,op_park
    movbz r4,[op_lo]
    sub   r4,#3
    cmp   r12,r4
    jmp   c,op_clr
    movbz r5,[op_rpm]
    add   r5,#4
    cmp   r13,r5
    jmp   ule,op_park
op_clr:
    movb  [op_act],zeros
    jmp   uc,op_exit
op_set:
    movb  rl4,#1
    movb  [op_act],rl4
op_park:
    movbz r12,[c_cam_exh_park]      ; return park angle into stock slew/PT1 filter
    rets
op_exit:
    movbz r12,[v_cam_ex_tgt_raw]    ; replaced instruction: normal unparked raw target into stock slew/PT1
    rets
""")

VVT_CAM_LEAD = Patch(
    "vvt_cam_lead", ((0xC0C84, "da0b56f8", "cam_load_lead"),),
    items=(
        Item("vl_on", 0x9F, "b", 0xFF, "1 = blend upcoming tip-in torque demand into VVT cam load (OFF by default, live-tunable)"),
        Item("vl_gain", 0xA0, "b", 0, "cam load lead gain: added load = damp_lag * vl_gain / 4 (24 = +6 load counts per 1/32 Nm)"),
    ),
    source="""
; Hook 0xC0C84 (cam_load_fault_snap): when enabled, nudges v_cam_load (0xD402) upward on positive tip-in
; so VVT phasers start moving ~100 ms earlier. Factory end-stops, slew, and VE feedback stay 100% stock.
cam_load_lead:
    calls cam_load_fault_snap
    calls pub_lv_ensure
    movb  rl4,[lv_vl_on]
    cmpb  rl4,#1
    jmp   ne,vl_done
    jb    v_eng_flags.0,vl_done
    jb    v_eng_flags.1,vl_done
    jb    v_eng_flags.5,vl_done
    jnb   v_eng_flags.3,vl_done
    jb    v_mon_flags.11,vl_done
    movb  rl4,[v_thr_limp_level]
    cmpb  rl4,#0
    jmp   ne,vl_done
    mov   r12,[v_tq_damp_lag]
    cmp   r12,#0
    jmp   sle,vl_done
    movbz r13,[lv_vl_gain]
    cmp   r13,#0
    jmp   eq,vl_done
    mov   r14,#2
    calls mul_shr_sat               ; r4 = min(65535, damp_lag * vl_gain / 4)
    mov   r12,[v_cam_load]
    mov   r13,r4
    calls add_sat_u16
    mov   [v_cam_load],r4
vl_done:
    rets
""")

LIVE_TUNE = Patch(
    "live_tune", ((0xAD2B0, "da0bf8ff", "diag_3d_live"),),
    items=(
        Item("lv_on", 0x83, "b", 0xFF, "1 = enable KWP2000 $3D live RAM tuning of 0xD7C0-0xD7FF (requires $27 01/02 unlock)"),
    ),
    source="""
; Hook 0xAD2B0 inside diag_svc_3d_boot (stock KWP2000 table 0x91AA2 already enforces physical addressing + $27 01/02 unlock).
; Wire format: 3D <A2> <A1> <A0> <N> [data0..data(N-1)]
;   - Reset to flash defaults: 3D 00 00 00 00 -> reloads 0xD7C0-0xD7FF from flash, clears lv_seq, replies 7D 00 00 00 00.
;   - Write live overlay: 0x00D7C0 <= addr, 1 <= N <= 64, addr + N <= 0x00D800 -> copies bytes, runs safety clamps, replies 7D A2 A1 A0 N.
;   - Everything outside 0xD7C0-0xD7FF is rejected with NRC 0x31 (RequestOutOfRange). Reverts automatically on key-off.
diag_3d_live:
    movb  rl1,[lv_on]               ; preserve r4/r5! sys_call_far_r4r5 jumps to r5:r4
    cmpb  rl1,#1
    jmp   eq,lt_run
    calls sys_call_far_r4r5         ; switched off: stock boot pass-through
    rets
lt_run:
    calls pub_lv_ensure
    push  r8
    push  r9
    mov   r8,[v_diag_len]
    cmp   r8,#5
    jmp   c,lt_bad_len
    mov   r9,[v_diag_req_ptr]       ; points at A2 (first byte after SID 0x3D)
    movb  rl4,[r9]                  ; A2
    movbz r4,rl4
    add   r9,#1
    movb  rl5,[r9]                  ; A1
    movbz r12,rl5
    shl   r12,#8
    add   r9,#1
    movb  rl5,[r9]                  ; A0
    movbz r5,rl5
    or    r12,r5                    ; r12 = 16-bit addr
    add   r9,#1
    movb  rl5,[r9]                  ; N
    movbz r13,rl5                   ; r13 = N
    add   r9,#1                     ; r9 = start of payload data
    mov   r5,r13
    add   r5,#5
    cmp   r8,r5
    jmp   ne,lt_bad_len
    cmp   r4,#0
    jmp   ne,lt_bad_addr
    ; Check reset magic: addr == 0x0000 and N == 0
    cmp   r12,#0
    jmp   ne,lt_chk_range
    cmp   r13,#0
    jmp   ne,lt_bad_addr
    calls pub_lv_load
    movb  [lv_seq],zeros
    jmp   uc,lt_ok
lt_chk_range:
    cmp   r13,#0
    jmp   eq,lt_bad_addr
    cmp   r13,#64
    jmp   ugt,lt_bad_addr
    cmp   r12,#lv_base              ; >= 0xD7C0
    jmp   c,lt_bad_addr
    mov   r5,r12
    add   r5,r13
    cmp   r5,#0xd800                ; <= 0xD800
    jmp   ugt,lt_bad_addr
lt_copy:
    movb  rl4,[r9]
    movb  [r12],rl4
    add   r9,#1
    add   r12,#1
    sub   r13,#1
    jmp   ne,lt_copy
    calls pub_lv_clamp
    movbz r4,[lv_seq]
    add   r4,#1
    movb  [lv_seq],rl4
lt_ok:
    mov   r4,#5
    mov   [v_diag_len],r4
    movb  [v_diag_nrc],zeros
    pop   r9
    pop   r8
    rets
lt_bad_len:
    movb  rl4,#0x13
    movb  [v_diag_nrc],rl4
    pop   r9
    pop   r8
    rets
lt_bad_addr:
    movb  rl4,#0x31
    movb  [v_diag_nrc],rl4
    pop   r9
    pop   r8
    rets
""")

PATCHES = (
    RAM_CLEAR, AIR_LEAD, PUMP_PRIME, CRUISE_SNAP, FAN_LEAD, HEAT_AND_LOG,
    IDLE_SUPPORT, COLD_GLIDE_AND_OIL, CRUISE_PLUS, CLUTCH_START,
    PEDAL_FINE_10MS, SCURVE_AND_RESERVE, VVT_OIL_PARK, VVT_CAM_LEAD, LIVE_TUNE,
)
