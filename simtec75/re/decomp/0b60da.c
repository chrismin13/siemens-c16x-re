// thr_limp_level @ 0b60da  (212 bytes)

/* E-gas limp level C804 from pedal/TPS/throttle fault bits; P2106 */

void thr_limp_level(void)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if (((v_mon_faults_c & 0x40) != 0) &&
     (((v_thr_limp_level == '\x10' || (v_thr_limp_level == ' ')) && ((DAT_00fda6 & 2) != 0)))) {
    v_thr_limp_level = 0x20;
    uVar1 = 4;
    goto LAB_0b619a;
  }
  if ((v_ped_start_cat_flags & 0x10) == 0) {
    if ((((v_mon_faults_a & 0x1000) == 0) && ((v_tps_start_flags & 0x100) == 0)) &&
       (((DAT_00fda6 & 1) == 0 && (((DAT_00fda4 & 0x8000) == 0 && ((DAT_00fda4 & 0x4000) == 0))))))
    {
      if (((v_ped_start_cat_flags & 2) == 0) &&
         (((((DAT_00fda4 & 0x200) == 0 && ((DAT_00fda4 & 0x800) == 0)) ||
           ((v_flt_present_bits & 0x100) == 0)) || ((v_flt_present_bits & 0x200) == 0)))) {
        if ((((DAT_00fda4 & 0x1000) == 0) && ((DAT_00fda4 & 0x2000) == 0)) &&
           ((((DAT_00fda4 & 0x200) == 0 &&
             (((DAT_00fda4 & 0x800) == 0 && ((DAT_00fda4 & 0x400) == 0)))) &&
            ((DAT_00fda6 & 2) == 0)))) {
          v_thr_limp_level = 0;
        }
        else {
          v_thr_limp_level = 3;
          uVar1 = 1;
        }
      }
      else {
        v_thr_limp_level = 8;
        uVar1 = 2;
      }
      goto LAB_0b619a;
    }
    if ((((v_ped_start_cat_flags & 2) != 0) || ((v_mon_faults_a & 0x1000) != 0)) ||
       (((v_mon_faults_c & 0x40) != 0 &&
        (((((DAT_00fda4 & 0x1000) != 0 || ((DAT_00fda4 & 0x2000) != 0)) ||
          (c_thr_tps_pair_lim < v_tps1_raw)) || (v_tps2_raw < c_thr_tps2_lim)))))) goto LAB_0b6142;
    v_thr_limp_level = 4;
  }
  else {
LAB_0b6142:
    v_thr_limp_level = 0x10;
  }
  uVar1 = 3;
LAB_0b619a:
  obd_fault_report(0x43,uVar1);
  DAT_00fda6 = DAT_00fda6 & 0xfff7 | ((v_flt_status_tmp & 2) >> 1) << 3;
  return;
}


/* ---- disassembly ----
0b60da  movb RL1,#0x0
0b60dc  jnb 0xfd28.0x6,0x0b6102
0b60e0  movb RL2,0xc804
0b60e4  cmpb RL2,#0x10
0b60e8  jmpr cc_EQ,0x0b60f0
0b60ea  cmpb RL2,#0x20
0b60ee  jmpr cc_NE,0x0b6102
0b60f0  LAB_0b60f0: jnb 0xfda6.0x1,0x0b6102
0b60f4  movb RL1,#0x20
0b60f8  movb 0xc804,RL1
0b60fc  movb RL1,#0x4
0b60fe  jmpa cc_UC,0x0b619a
0b6102  LAB_0b6102: jb 0xfd66.0x4,0x0b6142
0b6106  jb 0xfd20.0xc,0x0b611a
0b610a  jb 0xfd6a.0x8,0x0b611a
0b610e  jb 0xfda6.0x0,0x0b611a
0b6112  jb 0xfda4.0xf,0x0b611a
0b6116  jnb 0xfda4.0xe,0x0b6156
0b611a  LAB_0b611a: jb 0xfd66.0x1,0x0b6142
0b611e  jb 0xfd20.0xc,0x0b6142
0b6122  jnb 0xfd28.0x6,0x0b614c
0b6126  jb 0xfda4.0xc,0x0b6142
0b612a  jb 0xfda4.0xd,0x0b6142
0b612e  mov r12,0xd0c6
0b6132  cmp r12,0x826
0b6136  jmpr cc_UGT,0x0b6142
0b6138  mov r13,0xd0c8
0b613c  cmp r13,0x828
0b6140  jmpr cc_NC,0x0b614c
0b6142  LAB_0b6142: movb RL1,#0x10
0b6146  movb 0xc804,RL1
0b614a  jmpr cc_UC,0x0b6152
0b614c  LAB_0b614c: movb RL1,#0x4
0b614e  movb 0xc804,RL1
0b6152  LAB_0b6152: movb RL1,#0x3
0b6154  jmpr cc_UC,0x0b619a
0b6156  LAB_0b6156: jb 0xfd66.0x1,0x0b616a
0b615a  jb 0xfda4.0x9,0x0b6162
0b615e  jnb 0xfda4.0xb,0x0b6174
0b6162  LAB_0b6162: jnb 0xfd9e.0x8,0x0b6174
0b6166  jnb 0xfd9e.0x9,0x0b6174
0b616a  LAB_0b616a: movb RL1,#0x8
0b616c  movb 0xc804,RL1
0b6170  movb RL1,#0x2
0b6172  jmpr cc_UC,0x0b619a
0b6174  LAB_0b6174: jb 0xfda4.0xc,0x0b618c
0b6178  jb 0xfda4.0xd,0x0b618c
0b617c  jb 0xfda4.0x9,0x0b618c
0b6180  jb 0xfda4.0xb,0x0b618c
0b6184  jb 0xfda4.0xa,0x0b618c
0b6188  jnb 0xfda6.0x1,0x0b6196
0b618c  LAB_0b618c: movb RL1,#0x3
0b618e  movb 0xc804,RL1
0b6192  movb RL1,#0x1
0b6194  jmpr cc_UC,0x0b619a
0b6196  LAB_0b6196: movb 0xc804,0xff1c
0b619a  LAB_0b619a: mov [-r0],r1
0b619c  mov r12,#0x43
0b61a0  mov r1,[r0+]
0b61a2  movbz r13,RL1
0b61a4  calls 0x0b6f98
0b61a8  bmov 0xfda6.0x3,0xfd9c.0x1
0b61ac  rets
*/
