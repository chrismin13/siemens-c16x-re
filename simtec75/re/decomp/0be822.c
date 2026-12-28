// cam_in_sol_fault_rep @ 0be822  (60 bytes)

/* report intake cam solenoid fault id 0x5F (P0010, sym 1/2/3/0) -> v_flt_active_50.15 */

void cam_in_sol_fault_rep(byte param_1)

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
    obd_fault_report_deb(0x5f,uVar1);
    v_flt_active_50 = v_flt_active_50 & 0x7fff | ((v_flt_status_tmp & 2) >> 1) << 0xf;
  }
  PSW = PSW & 0xffbf | (v_flt_active_50 >> 0xf) << 6;
  return;
}


/* ---- disassembly ----
0be822  mov r2,r12
0be824  cmpb RL2,#0x0
0be826  jmpr cc_EQ,0x0be858
0be828  movb RL1,#0x0
0be82a  movb RL3,RL2
0be82c  andb RL3,#0x7
0be82e  jmpr cc_EQ,0x0be846
0be830  jnb r2.0x0,0x0be838
0be834  movb RL1,#0x1
0be836  jmpr cc_UC,0x0be846
0be838  LAB_0be838: jnb r2.0x1,0x0be840
0be83c  movb RL1,#0x2
0be83e  jmpr cc_UC,0x0be846
0be840  LAB_0be840: jnb r2.0x2,0x0be846
0be844  movb RL1,#0x3
0be846  LAB_0be846: mov [-r0],r1
0be848  mov r12,#0x5f
0be84c  mov r1,[r0+]
0be84e  movbz r13,RL1
0be850  calls 0x0b6b68
0be854  bmov 0xfda8.0xf,0xfd9c.0x1
0be858  LAB_0be858: bmov 0xff10.0x6,0xfda8.0xf
0be85c  rets
*/
