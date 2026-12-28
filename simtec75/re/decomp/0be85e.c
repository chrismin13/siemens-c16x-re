// cam_ex_sol_fault_rep @ 0be85e  (60 bytes)

/* report exhaust cam solenoid fault id 0x5E (P0013, sym 1/2/3/0) -> v_flt_active_50.14 */

void cam_ex_sol_fault_rep(byte param_1)

{
  undefined1 uVar1;
  
  if (param_1 != 0) {
    uVar1 = 0;
    if ((param_1 & 7) != 0) {
      if ((param_1 & 1) == 0) {
        if ((param_1 & 2) == 0) {
          if ((param_1 & 4) != 0) {
            uVar1 = 3;
          }
        }
        else {
          uVar1 = 2;
        }
      }
      else {
        uVar1 = 1;
      }
    }
    obd_fault_report_deb(0x5e,uVar1);
    v_flt_active_50 = v_flt_active_50 & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
  }
  PSW = PSW & 0xffbf | ((v_flt_active_50 & 0x4000) >> 0xe) << 6;
  return;
}


/* ---- disassembly ----
0be85e  mov r2,r12
0be860  cmpb RL2,#0x0
0be862  jmpr cc_EQ,0x0be894
0be864  movb RL1,#0x0
0be866  movb RL3,RL2
0be868  andb RL3,#0x7
0be86a  jmpr cc_EQ,0x0be882
0be86c  jnb r2.0x0,0x0be874
0be870  movb RL1,#0x1
0be872  jmpr cc_UC,0x0be882
0be874  LAB_0be874: jnb r2.0x1,0x0be87c
0be878  movb RL1,#0x2
0be87a  jmpr cc_UC,0x0be882
0be87c  LAB_0be87c: jnb r2.0x2,0x0be882
0be880  movb RL1,#0x3
0be882  LAB_0be882: mov [-r0],r1
0be884  mov r12,#0x5e
0be888  mov r1,[r0+]
0be88a  movbz r13,RL1
0be88c  calls 0x0b6b68
0be890  bmov 0xfda8.0xe,0xfd9c.0x1
0be894  LAB_0be894: bmov 0xff10.0x6,0xfda8.0xe
0be898  rets
*/
