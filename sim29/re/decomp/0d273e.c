// sys_task_09_seg_b @ 0d273e  (30 bytes)

/* Task 0x09 (segment Q1 group B): high-RPM cyl cut 0d3a4a, seg air-charge 0c7c3e, 0cb64e, cyl
   disable mask 0b7d40, fuel-cut pattern 0b7bfc */

void sys_task_09_seg_b(void)

{
  ushort uVar1;
  
  fuel_rpm_cyl_cut_seg();
  uVar1 = DAT_00fd74;
  if ((uVar1 & 0x40) == 0) {
    air_model_seg_task();
  }
  misf_test_pattern_inject();
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x8000) != 0) {
    fuel_cyl_disable_mask();
  }
  fuel_cut_pattern_seg();
  return;
}


/* ---- disassembly ----
0d273e  calls 0x0d3a4a
0d2742  jb 0xfd74.0x6,0x0d274a
0d2746  calls 0x0c7c3e
0d274a  LAB_0d274a: calls 0x0cb64e
0d274e  jnb 0xfd30.0xf,0x0d2756
0d2752  calls 0x0b7d40
0d2756  LAB_0d2756: calls 0x0b7bfc
0d275a  rets
*/
