"""Physical units for Simtec 75 map axes and values.

Axis breakpoints are compared directly against a RAM variable, so an axis takes the unit of its input variable
(found by tools.simtec_mappack.inputs). Each entry below gives the label, the unit and the TunerPro-style equation
from the raw value X, plus where the scaling comes from. Only scalings that are written down in the notes or
symbols are listed; everything else stays raw (equation "X").

Edit this file when a note establishes a new scaling, then rerun `python3 -m tools.simtec_mappack build`.
"""
from __future__ import annotations

from .units_data import VALUE_UNITS

# RAM address -> (label, unit, equation of raw X, source)
RAM_UNITS: dict[int, tuple[str, str, str, str]] = {
    0xCADA: ("rpm", "rpm", "X*32", "v_rpm32 = rpm/32 (symbols/00_known)"),
    0xCA6F: ("rpm (knock, hysteresis)", "rpm", "X*32", "v_knk_rpm32_hyst, rpm/32"),
    0xC1E6: ("rpm (monitor)", "rpm", "X*32", "v_mon_rpm, rpm/32 (notes/04: mon rpm 26 = 832 rpm)"),
    0xE15A: ("rpm", "rpm", "X", "v_rpm, 1 rpm/bit (pedal-map axes 0xE4C6/0xE4C8 are PT1 copies of it)"),
    0xE4C6: ("rpm (filtered, standstill pedal)", "rpm", "X", "PT1 of v_rpm (ECU_SIMTEC75 §5)"),
    0xE4C8: ("rpm (filtered, moving pedal)", "rpm", "X", "PT1 of v_rpm (ECU_SIMTEC75 §5)"),
    0xCB55: ("coolant", "°C", "X*0.75-48", "v_ect, raw*0.75-48 (re/README)"),
    0xCB56: ("coolant (substitute)", "°C", "X*0.75-48", "v_ect substitute"),
    0xCB57: ("coolant at start", "°C", "X*0.75-48", "v_ect_start"),
    0xC1F1: ("coolant (monitor)", "°C", "X*0.75-48", "v_mon_coolant, rate-limited copy of v_ect"),
    0xC7FA: ("thermostat target coolant", "°C", "X*0.75-48", "v_thst_target"),
    0xCB4F: ("intake air", "°C", "X*0.75-48", "v_iat, raw*0.75-48"),
    0xCB19: ("oil (modelled)", "°C", "X-40", "v_oil_temp, raw-40"),
    0xC1E1: ("cam solenoid temp", "°C", "X-40", "v_cam_sol_temp, raw-40"),
    0xCB35: ("pedal", "%", "X*100/255", "v_pedal_pos 0..255 = 0..100 %"),
    0xC1EB: ("pedal (monitor)", "%", "X*100/255", "v_mon_pedal"),
    0xCD3A: ("battery", "V", "X/10", "v_ubatt 0.1 V/bit"),
    0xCBC6: ("vehicle speed", "km/h", "X", "v_vehicle_speed"),
    0xCBC5: ("gear", "gear", "X", "v_gear (0 = not engaged)"),
    0xCBC2: ("gear (copy)", "gear", "X", "copy of v_gear (notes/22)"),
    0xCBC3: ("gear (copy)", "gear", "X", "copy of v_gear (notes/22)"),
    0xD534: ("intake cam actual", "°CA", "X*0.375", "v_cam_in_pos_ve = copy of 0xD41E (notes/30_vvt; park 216 = 81.0 degCA)"),
    0xD668: ("exhaust cam actual", "°CA", "X*0.375", "v_cam_ex_pos_ve = copy of 0xD552 (notes/30_vvt; park 171 = 64.1 degCA)"),
    0xD508: ("intake cam target", "°CA", "X*0.375", "v_cam_in_tgt (notes/30_vvt; park 216 = 81.0 degCA)"),
    0xD63C: ("exhaust cam target", "°CA", "X*0.375", "v_cam_ex_tgt (notes/30_vvt; park 171 = 64.1 degCA)"),
    0xD41E: ("intake cam (filtered)", "°CA", "X*0.375", "v_cam_in_pos_filt (notes/30_vvt)"),
    0xD552: ("exhaust cam (filtered)", "°CA", "X*0.375", "v_cam_ex_pos_filt (notes/30_vvt)"),
    0xD6DF: ("air charge (high byte)", "mg/stroke", "X*3125/576", "high byte of v_air_charge_pred (0c566e + OBD PID 0x10)"),
    0xCA6E: ("air charge (knock, hyst)", "mg/stroke", "X*3125/576", "v_knk_load_hyst, high byte of air charge"),
    0xC1C2: ("air charge (monitor)", "mg/stroke", "X*3125/576", "v_mon_load_main = copy of 0xD6DF"),
    0xE3A1: ("air charge (misfire)", "mg/stroke", "X*3125/576", "misfire load byte (same scale as 0xD6DF)"),
    0xD6DE: ("air charge (predicted)", "mg/stroke", "X/47.18592", "v_air_charge_pred (0c566e: flow*0xC000/(rpm*4) at 1/32 kg/h)"),
    0xD402: ("air charge (VVT)", "mg/stroke", "X/47.18592", "v_cam_load = snapshot of v_air_charge_sp"),
    0xE50A: ("air charge setpoint", "mg/stroke", "X/47.18592", "v_air_charge_sp (inverse torque model)"),
    0xD6E4: ("air mass flow (ref)", "kg/h", "X/32", "v_air_flow_ref = MAF/modeled flow (OBD PID 0x10 0xDE38)"),
    0xD6E8: ("cylinder air mass flow", "kg/h", "X/32", "v_air_flow_cyl (0c566e, 1/32 kg/h)"),
    0xD706: ("barometric pressure", "kPa", "X/120.6", "v_air_p_amb (OBD PID 0x0B 0x21F, 0c5c16 0x5E38=200 kPa)"),
    0xD702: ("manifold pressure (model)", "kPa", "X/120.6", "v_air_p_man (120.6 LSB/kPa)"),
    0xD6FE: ("manifold pressure ratio", "ratio", "X/65536", "v_air_pratio = p_man/p_up (0..65535 = 0..1.0)"),
    0xE74E: ("lambda", "lambda", "X/1024", "v_lam_w, 1024 = lambda 1.0 (notes/28_spark_path)"),
    0xCBB0: ("oil / creep temp", "°C", "X-40", "v_ezt_creep_temp = copy of oil temp 0xCB19 (notes/35)"),
    0xCC74: ("base fuel pulse", "ms", "X*16/3000", "v_fuel_base, 5.333 us/tick (notes/27)"),
    0xE718: ("total injector pulse", "ms", "X*16/3000", "v_inj_qty_total, 5.333 us/tick"),
    0xE46E: ("coolant (0.25-step)", "°C", "X*0.1875-48", "v_ect_q2 = v_ect<<2 (notes/31)"),
    0xE45C: ("catalyst temp (scaled)", "°C", "(X-2114)/64", "v_cat_temp_scaled = 4*0xE45A + 0x842 (0ce92a, OBD PID 0x3C)"),
    0xE45D: ("catalyst temp (high byte)", "°C", "X*4-33", "high byte of v_cat_temp_scaled (notes/38)"),
    0xCB44: ("ambient air", "°C", "X*0.75-48", "v_amb_temp"),
    0xC1B0: ("ambient air (slow)", "°C", "X*0.75-48", "v_thst_amb (notes/47)"),
    0xCB32: ("coolant at start", "°C", "X*0.75-48", "v_ect_start_copy (0cc142)"),
    0xCBE5: ("coolant at start", "°C", "X*0.75-48", "v_start_coolant_ase, copy of v_ect"),
    0xCB53: ("coolant (unfiltered)", "°C", "X*0.75-48", "v_ect_raw (0cef58)"),
    0xCB54: ("coolant at start", "°C", "X*0.75-48", "v_ect_plaus_start (0cef58)"),
    0xCB5A: ("radiator outlet (unfiltered)", "°C", "X*0.75-48", "v_ect2_raw (0cef58)"),
    0xCB5B: ("radiator outlet at start", "°C", "X*0.75-48", "v_ect2_plaus_start (0cef58)"),
    0xCB1A: ("highest oil temp since start", "°C", "X-40", "v_oil_temp_peak"),
    0xC77D: ("gearbox temperature", "°C", "X-40", "v_can_tcu_temp (0b0aee)"),
    0xCB67: ("oil - ambient", "K", "X", "v_oil_delta_amb"),
    0xCB68: ("oil - coolant", "K", "X-128", "v_oil_delta_ect"),
    0xE592: ("torque target (indicated)", "Nm", "X/32", "v_tq_target_ind (notes/41)"),
    0xE50C: ("indicated torque request (air)", "Nm", "X/32", "notes/41"),
    0xCFFE: ("indicated torque", "Nm", "X/32", "notes/41"),
    0xE5F1: ("monitor permitted torque", "Nm", "X*2", "v_mon_tq_permitted_hi, monitor torque is 2 Nm per count (notes/40, 41)"),
    0xE616: ("battery (slow)", "V", "X/2560", "v_ubat_f_tq (notes/41)"),
    0xE666: ("wanted share of working cylinders", "%", "X*100/32768", "v_cyl_cut_eff (notes/41)"),
    0xD6EA: ("air charge (cylinder)", "mg/stroke", "X/47.18592", "v_air_charge_cyl (0c566e)"),
    0xE3A0: ("air charge (misfire)", "mg/stroke", "X/47.18592", "v_misf_load_seg, same scale as 0xD6DE"),
    0xE16A: ("idle target", "rpm", "X", "v_idle_target"),
    0xD760: ("air mass flow setpoint", "kg/h", "X/32", "v_air_flow_sp (0c577a)"),
    0xE6FE: ("outside - manifold pressure", "kPa", "X/120.6", "v_baro_minus_map"),
    0xD764: ("manifold pressure ratio setpoint", "ratio", "X/65536", "v_air_pratio_sp (0c577a)"),
    0xE736: ("time since engine stop", "s", "X", "v_stop_time_s (0d5234)"),
    0xD02A: ("canister load", "ratio", "X/8192", "v_evap_can_load, kg vapour per kg air (notes/44)"),
    0xCC20: ("spark later than optimum", "°CA", "X*0.375", "v_ign_retard_base (0dc4ee)"),
    0xC92C: ("spark later than optimum", "°CA", "X*0.375", "v_ign_retard_used"),
    0xE588: ("indicated torque request", "Nm", "X/32", "v_tq_ind_req, 1/32 Nm (notes/11)"),
    0xE742: ("engine run time", "s", "X*0.1", "v_run_time_100ms, 100 ms ticks"),
    0xC7D9: ("cruise state time", "s", "X*0.1", "v_cru_state_time, 100 ms passes (notes/36)"),
    0xE39E: ("rpm (misfire)", "rpm", "X", "misfire rpm word, 1 rpm/LSB"),
    0xE658: ("throttle inlet - manifold pressure", "kPa", "X/120.6", "v_air_p_up_nom - v_air_p_man (0d3634), 120.6 LSB/kPa"),
    0xE172: ("rpm / idle target", "% of idle speed", "X*100/8192", "v_rpm_idle_ratio, 8192 = 1.0 (0c7eb8)"),
}

# Inputs with a known meaning but no established physical scaling: RAM address -> (label, source). Shown raw.
RAM_LABELS: dict[int, tuple[str, str]] = {
    0xC74D: ("A/C pressure", "v_ac_pressure; bar per count not proven (notes/47)"),
    0xCBC4: ("engine rpm per km/h", "v_rpm_per_speed_hi (0d410c)"),
    0xE690: ("engine rpm per km/h (x256)", "v_rpm_per_speed_f (0d410c)"),
    0xE738: ("start segment count", "notes/13: start decay vs segment count"),
}

# Inputs that the code offsets before the lookup: (RAM address, transform suffix) -> (label, unit, equation, source).
# "~add #0x8000" turns a signed word into an unsigned axis value, "~addb #0x80" a signed byte.
RAM_UNITS_XFORM: dict[tuple[int, str], tuple[str, str, str, str]] = {
    (0xD180, "~add #0x8000"): ("vehicle acceleration", "m/s²", "(X-32768)/46", "v_veh_accel, 46 = 1 m/s² (symbols)"),
    (0xE170, "~add #0x8000"): ("idle rpm error", "rpm", "X-32768", "v_idle_err, + = below target"),
    (0xD3BA, "~add #0x8000"): ("idle rpm error (filtered)", "rpm", "X-32768", "v_idle_err_f, + = below target"),
    (0xC811, "~addb #0x80"): ("thermostat target - coolant", "K", "(X-128)*0.75", "v_fan_thsterr_h (0b623a)"),
    (0xC810, "~addb #0x80"): ("coolant - radiator outlet", "K", "(X-128)*0.75", "v_fan_ectdiff_h (0b623a)"),
    (0xD1CA, "~add #0x8000"): ("coolant change", "K/s", "(X-32768)*0.75/256", "v_ect_rate_f (notes/47)"),
    (0xE5F6, "~add #0x8000"): ("A/C torque", "Nm", "(X-32768)/32", "v_ac_torque (notes/41)"),
    (0xCADB, "~addb #0x80"): ("rpm gradient", "rpm/s", "(X-128)*32", "v_rpm_grad, ~32 rpm/s per unit"),
    (0xC938, "~addb #0x80"): ("rpm gradient (idle P/D)", "rpm/s", "(X-128)*32", "v_idle_pd_grad, copy of v_idle_grad_f"),
    (0xC93D, "~addb #0x80"): ("rpm gradient (idle I)", "rpm/s", "(X-128)*32", "v_idle_i_grad, copy of v_idle_grad_f"),
    (0xD060, "~add #0x8000"): ("outside - manifold pressure", "kPa", "(X-32768)/120.6", "v_evap_dp_man"),
    (0xE4E6, "~add #0x8000"): ("torque target", "Nm", "(X-32768)/32", "v_tq_target (notes/11)"),
    (0xC937, "~addb #0x80"): ("rpm gradient (filtered)", "rpm/s", "(X-128)*32", "v_idle_grad_f, ~32 rpm/s per unit"),
    (0xC7F9, "~addb #0x80"): ("thermostat target - coolant", "K", "(X-128)*0.75", "v_thst_err, s8 raw coolant units"),
    (0xCFF0, "~add #0x8000"): ("actual indicated torque", "Nm", "(X-32768)/32", "v_tq_act_ind, 1/32 Nm (notes/11, med)"),
    (0xE59A, "~add #0x8000"): ("torque target - damped torque", "Nm", "(X-32768)/32", "v_tq_damp_gap = 0xE598 - damped, 1/32 Nm"),
    (0xE39E, "~shr #0x5"): ("rpm (misfire, /32)", "rpm", "X*32", "misfire rpm >> 5, 32 rpm/LSB"),
}

# Units for map/scalar values, keyed by symbol name. (unit, equation, source)
NAME_UNITS: dict[str, tuple[str, str, str]] = {
    **VALUE_UNITS,
    "c_idle_i_min_dis": ("Nm", "(X-65536)/32", "s16 stored as u16, 1/32 Nm like c_idle_i_max_dis (0bb8d2)"),
    "m_ped_man_standstill": ("% demand", "X*100/65535", "pedal maps: u16 0..65535 = 0..100 % (ECU_SIMTEC75 §5)"),
    "m_ped_man_moving": ("% demand", "X*100/65535", "pedal maps"),
    "m_ped_man_sport_standstill": ("% demand", "X*100/65535", "pedal maps"),
    "m_ped_man_sport_moving": ("% demand", "X*100/65535", "pedal maps"),
}

# Patterns in a symbol comment that state a value scaling outright. (regex, unit, equation)
COMMENT_UNITS: list[tuple[str, str, str]] = [
    (r"\bu8 0\.1 V\b", "V", "X/10"),
    (r"\b0x8000 = 1\.0\b", "factor", "X/32768"),
    (r"\b128 = (x)?1\.0\b", "factor", "X/128"),
    (r"\b4096 = 100 ?%", "%", "X*100/4096"),
    (r"\b0x400 = 1\.0\b", "factor", "X/1024"),
    (r"\braw ?\* ?0\.75 ?- ?48\b|\b0\.75x-48\b", "°C", "X*0.75-48"),
    (r"\b1/32 Nm\b", "Nm", "X/32"),
]


def axis_label(src: str | None):
    """(label, source) for a raw input that has a meaning but no physical scaling."""
    base = (src or "").split("~")[0]
    if base.startswith("0x"):
        return RAM_LABELS.get(int(base, 16))
    return None


def axis_unit(src: str | None):
    """(label, unit, equation, source) for an axis input source string from inputs.source()."""
    if not src:
        return None
    base, _, xf = src.partition("~")
    if not base.startswith("0x"):
        return None
    a = int(base, 16)
    if xf:
        return RAM_UNITS_XFORM.get((a, "~" + xf))
    return RAM_UNITS.get(a)
