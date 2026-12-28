"""Names whose own comment said they were wrong, renamed everywhere (2026-12-25, more on 2026-12-26). Old name -> new name.

    python3 ecu/simtec75/re/scripts/rename_wrong_names_2026-12-25.py [--write]

Replaces whole words in every tracked text file, then `ApplySymbols.java` puts the names into the Ghidra project.
Old notes and commits may still use the left column.
"""
import re
import subprocess
import sys
from pathlib import Path

M = {
    # cams
    "c_cam_adapt_step_dur": "c_cam_react_move_min",          # a distance, not a time
    "c_cam_park_band": "c_cam_full_travel_band",             # at the other end stop
    "c_cam_ex_limp_tgt": "c_cam_ex_fixed_tgt",               # constant-target switch, not limp mode
    "c_cam_in_limp_tgt": "c_cam_in_fixed_tgt",
    "c_cam_diag_slow_scale": "c_cam_diag_pass_move",         # how far it must move to count as a pass
    "m_cam_adapt_lim": "m_cam_adapt_slow_add",               # added, not a limit
    "m_cam_dither_amp": "m_cam_dither_cycles",               # number of shakes, not their size
    "m_cam_diag_err_wt": "m_cam_learn_samples",
    # torque
    "c_ign_filt_gain_ezt": "c_tq_standstill_gain_ezt",       # size of the standstill torque add-on, no spark filter
    "c_ign_filt_gain_man": "c_tq_standstill_gain_man",
    "c_ign_filt_gain_auto": "c_tq_standstill_gain_auto",
    "c_tq_tcu_pi_lim": "c_tq_tcu_excess_sum_max",            # a time-out on the excess, no PI controller
    "c_tq_tcu_pi_step": "c_tq_tcu_excess_thr",
    "c_tq_msr_pi_lim": "c_tq_msr_excess_sum_max",
    "c_tq_msr_pi_step": "c_tq_msr_excess_thr",
    "m_cyl_cut_count": "m_cyl_cut_pattern",                  # a place in the pattern table, not a count
    # A/C and fan: "start" is full load below 512 rpm
    "c_ac_start_rpm32": "c_ac_wot_low_rpm32",
    "c_ac_start_delay_base": "c_ac_wot_low_off_time",
    "c_ac_after_start_delay": "c_ac_wot_low_holdoff",
    "c_ac_on_reserve_start": "c_ac_on_reserve_wot",
    "c_ac_relay_at_delay": "c_ac_report_delay_ezt",          # delays the CAN report, not the relay
    "c_fan_thsterr_decay": "c_fan_thsterr_hyst",
    "c_fan_ectdiff_decay": "c_fan_ectdiff_hyst",
    "c_fan_afterrun_min_time": "c_fan_afterrun_max_time",
    # throttle after key-off, not limp mode
    "c_thr_limp_timer": "c_thr_keyoff_time",
    "m_thr_limp_curve": "m_thr_keyoff_curve",
    # fuel, spark, mixture
    "c_coil_dwell_cold_cnt": "c_coil_multispark_pause",      # a time, not a count
    "c_coil_cut_en": "c_cyl_cut_no_enrich",                  # only stops the enrichment
    "m_ign_start_clutch": "m_ign_start_ezt",                 # Easytronic, not the clutch
    "m_start_rise_max_auto": "m_start_rise_max_ezt",
    "m_start_rise_min_auto": "m_start_rise_min_ezt",
    "m_start_qty_factor": "m_warmup_weight_crank",           # warm-up petrol, not the cranking petrol
    "m_lam_ofs_init": "m_lam_rear_p_weight",
    "c_lam_steady_flag8_lo": "c_lam_steady_thr_move_set",    # above it: not steady
    "c_lam_steady_flag8_hi": "c_lam_steady_thr_move_clr",
    "v_lam_fa_ratio": "v_lam_cmd",                           # bigger = leaner: lambda, not fuel/air
    "lam_fuel_air_ratio": "lam_cmd_calc",
    "m_air_upstream_dp": "m_air_flow_dp",                    # probably exhaust back-pressure
    "m_evap_valve_model_7315d": "m_evap_flow_baro_corr",
    "m_evap_valve_model_73255": "m_evap_flow_iat_corr",
    # misfires
    "c_misf_lim_hold_reload": "c_misf_low_fuel_hold",
    "c_misf_inh_fd7e_14_en": "c_misf_inh_hot_restart_en",
    # idle
    "m_idle_ovr_gain_b": "m_idle_ovr_filt",
    "m_idle_ovr_gain_a": "m_idle_ovr_gain",
    "v_idle_floor_nv_clutch": "v_idle_floor_auto_gear",
    "v_idle_tq_d": "v_idle_tq_spark",                        # the spark part, no separate derivative
    # safety check
    "c_mon_qa_seq_tol": "c_mon_ped2_tol",                    # compares pedal sensor 2, no question/answer
    "mon_qa_seq_check": "mon_ped2_compare",
    "m_ect_unused_zero": "m_ect2_change_min",                # it is read
    "c_ubatt_ok_lo": "c_ubatt_flag13_v",                     # no partner of c_ubatt_ok_hi, and its flag is not read
    # petrol level
    "m_diag_pid_scale_a": "m_fuel_lvl_tank_wired",
    "m_diag_pid_scale_b": "m_fuel_lvl_tank_can",
    # immobiliser
    "imm_response_eval": "imm_start_check",
    "imm_request_start": "imm_block_engine",
    "imm_request_alt": "imm_release_engine",
    # ECU internals
    "v_tcu_382_b7": "v_tcu_382_b3",
    "v_clutch_flags": "v_start_gear_flags",                  # cold-start catalyst, gearbox type, hot restart, clutch
    "v_flt_stored_bits": "v_flt_present_bits",
    "v_isotp_tx_remain": "v_isotp_remain",                   # both directions
    "v_isotp_tx_ptr": "v_isotp_buf_ptr",
    # spark trims: the old numbers were places in the firing order 1-3-4-2, not cylinders
    "c_ign_cyl_ofs_1": "c_ign_ofs_cyl1",
    "c_ign_cyl_ofs_2": "c_ign_ofs_cyl3",
    "c_ign_cyl_ofs_3": "c_ign_ofs_cyl4",
    "c_ign_cyl_ofs_4": "c_ign_ofs_cyl2",
    # O2 sensor heaters: "1" was the rear sensor (B1S2) and "2" the front one (B1S1)
    "lam_o2h1_start": "lam_o2h_rear_start",
    "lam_o2h1_stop": "lam_o2h_rear_stop",
    "lam_o2h1_reset": "lam_o2h_rear_reset",
    "lam_o2h1_ctrl_task": "lam_o2h_rear_ctrl_task",
    "lam_o2h1_timer_cb": "lam_o2h_rear_timer_cb",
    "lam_o2h2_start": "lam_o2h_front_start",
    "lam_o2h2_stop": "lam_o2h_front_stop",
    "lam_o2h2_reset": "lam_o2h_front_reset",
    "lam_o2h2_ctrl_task": "lam_o2h_front_ctrl_task",
    "lam_o2h2_timer_cb": "lam_o2h_front_timer_cb",
    "v_o2h1_heat_tmr": "v_o2h_rear_heat_tmr",
    "v_o2h1_sat_tmr": "v_o2h_rear_sat_tmr",
    "v_o2h1_pi_gain": "v_o2h_rear_pi_gain",
    "v_o2h2_init_temp_idx": "v_o2h_front_init_temp_idx",
    "v_o2h2_init_volt": "v_o2h_front_init_volt",
    "v_o2h2_state_tmr": "v_o2h_front_state_tmr",
    "v_o2h2_v_eff": "v_o2h_front_v_eff",
    "v_o2h2_hi_tmr": "v_o2h_front_hi_tmr",
    "v_o2h2_cap_tmr": "v_o2h_front_cap_tmr",
    "ax_lam_o2h1_ctrl_task_70a9c": "ax_lam_o2h_rear_ctrl_task_70a9c",
    "ax_lam_o2h1_ctrl_task_70aa3": "ax_lam_o2h_rear_ctrl_task_70aa3",
    "ax_lam_o2h1_ctrl_task_7104c": "ax_lam_o2h_rear_ctrl_task_7104c",
    "ax_lam_o2h2_start_70aaa": "ax_lam_o2h_front_start_70aaa",
    "ax_lam_o2h2_start_70ab1": "ax_lam_o2h_front_start_70ab1",
    "ax_lam_o2h2_start_70ab8": "ax_lam_o2h_front_start_70ab8",
    "ax_lam_o2h2_ctrl_task_70abf": "ax_lam_o2h_front_ctrl_task_70abf",
    "ax_lam_o2h2_ctrl_task_70ac6": "ax_lam_o2h_front_ctrl_task_70ac6",
}
RX = re.compile(r"(?<![A-Za-z0-9_])(" + "|".join(sorted(map(re.escape, M), key=len, reverse=True)) + r")(?=_data\b|(?![A-Za-z0-9_]))")

if __name__ == "__main__":
    root = Path(__file__).resolve().parents[4]
    have = subprocess.run(["git", "grep", "-hwoE", "|".join(M.values()), "--", ":!*rename_wrong_names*"], cwd=root, capture_output=True, text=True).stdout
    if have:
        print("already there:", sorted(set(have.split())))
    files = subprocess.run(["git", "grep", "-lE", "|".join(M)], cwd=root, capture_output=True, text=True).stdout.split("\n")
    total = {}
    for f in filter(None, files):
        p = root / f
        if p == Path(__file__).resolve() or "/program/" in f:  # patches.py has its own labels: v_clutch_flags is 0xFD40 there
            continue
        s = p.read_text(errors="surrogateescape")
        t, n = RX.subn(lambda m: M[m.group(1)], s)
        if n:
            total[f] = n
            if "--write" in sys.argv:
                p.write_text(t, errors="surrogateescape")
    dec = [f for f in total if "/decomp/" in f]
    print(f"{sum(total.values())} places in {len(total)} files ({len(dec)} of them decompiled functions)")
    for f, n in total.items():
        if f not in dec:
            print(f"  {n:4} {f}")
