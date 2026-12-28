import re, sys, pathlib
M = {
 'ign_isr_cc0':'inj_isr_cc0','ign_isr_cc1':'inj_isr_cc1','ign_isr_cc2':'inj_isr_cc2','ign_isr_cc3':'inj_isr_cc3',
 'fuel_isr_cc4':'ign_isr_cc4','fuel_isr_cc5':'ign_isr_cc5','fuel_isr_cc6':'ign_isr_cc6','fuel_isr_cc7':'ign_isr_cc7',
 'fuel_isr_cc4_bogus':'ign_isr_cc4_bogus','fuel_isr_epilogue':'ign_isr_epilogue',
 'fuel_isr_cc31_kick':'ign_isr_cc31_kick','fuel_isr_cc27_close':'ign_isr_cc27_spark',
 'fuel_trap69_reset':'ign_trap69_reset','fuel_isr_t2_abort':'ign_isr_t2_abort',
 'ign_isr_cc25':'inj_isr_cc25','ign_trap67_resched':'inj_trap67_resched','ign_isr_xp2':'inj_isr_xp2','ign_trap68_reset':'inj_trap68_reset',
 'fuel_inj_hw_init':'ign_hw_init','ign_hw_init':'inj_hw_init',
 'fuel_inj_hw_off':'ign_hw_off','ign_hw_off':'inj_hw_off',
 'fuel_inj_test_pulse':'ign_test_pulse','ign_test_pulse':'inj_test_pulse',
 'fuel_inj_force_off':'ign_force_off','ign_coil_force_high':'inj_force_closed','ign_coil_force_low':'inj_force_open',
 'diag_devctl_inj_test':'diag_devctl_ign_test','diag_devctl_ign_test':'diag_devctl_inj_test',
 'diag_devctl_inj_stop':'diag_devctl_ign_stop','diag_devctl_ign_stop':'diag_devctl_inj_stop',
 'v_ign_test_mask':'v_inj_test_mask',
 'v_ign_cut_rot':'v_inj_skip_rot','v_ign_cut_pat':'v_inj_skip_pat','v_inj_enable_pattern':'v_inj_skip_req',
 'v_ign_time_acc':'v_inj_time_acc','ign_time_acc_delta':'inj_time_acc_delta',
 'v_inj_state':'v_ign_state','v_inj_close_rd':'v_spark_q_rd','v_inj_close_wr':'v_spark_q_wr',
 'v_inj_close_time':'v_spark_q_time','v_inj_close_id':'v_spark_q_id','v_inj_kick_cyl':'v_ign_kick_cyl',
 'v_inj_open_bits':'v_coil_on_bits','v_inj_open_stamp':'v_coil_on_stamp',
 'v_ign_coil_flags':'v_inj_evt_flags','crk_ang_inj_trigger':'crk_ang_ign_trigger','sys_ubatt_inj_init':'sys_ubatt_coil_init',
}
rx = re.compile(r'\b(' + '|'.join(sorted(map(re.escape, M), key=len, reverse=True)) + r')\b')
tot = 0
for p in sys.argv[1:]:
    f = pathlib.Path(p); s = f.read_text(errors='surrogateescape')
    n = rx.subn(lambda m: M[m.group(1)], s)
    if n[1]: f.write_text(n[0], errors='surrogateescape'); tot += n[1]; print(n[1], p)
print('total', tot)
