// cam_sol_stage_diag @ 0be6ee  (308 bytes)

/* cam intake/exhaust solenoid output-stage fault check (P0010/P0013), called from obd_outdiag_task
    */

void cam_sol_stage_diag(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  lib_step2d_u8_x8y8(0x9c32,v_cam_sol_temp,v_ubatt);
  uVar2 = (PSW & 8) >> 3 ^ 1;
  PSW = PSW & 0xffbf | uVar2 << 6;
  uVar1 = v_cam_flags & 0xfffe | uVar2;
  if (v_cam_in_struct == '\0') {
    DAT_00d4fc = DAT_00d4fc + '\x01';
    if ((((uVar2 == 0) || ((v_cam_flags & 4) != 0)) || (DAT_00d489 != '\0')) ||
       ((v_cam_in_pwm_duty <= (ushort)c_cam_sol_diag_lo * 0x100 ||
        ((ushort)c_cam_sol_diag_hi * 0x100 <= v_cam_in_pwm_duty)))) {
      uVar3 = 0;
    }
    else {
      uVar3 = 0x10;
      if ((DAT_00f974 & 0x2000) != 0) {
        if ((DAT_00f968 & 0x2000) == 0) {
          if ((DAT_00f96c & 0x2000) == 0) {
            if ((DAT_00f970 & 0x2000) != 0) {
              uVar3 = 0x14;
              DAT_00f970 = DAT_00f970 & 0xdfff;
            }
          }
          else {
            uVar3 = 0x12;
            DAT_00f96c = DAT_00f96c & 0xdfff;
          }
        }
        else {
          uVar3 = 0x11;
          DAT_00f968 = DAT_00f968 & 0xdfff;
        }
      }
    }
    v_cam_flags = uVar1;
    cam_in_sol_fault_rep(uVar3);
    uVar1 = v_cam_flags;
  }
  v_cam_flags = uVar1;
  if (v_cam_ex_struct == '\0') {
    DAT_00d630 = DAT_00d630 + '\x01';
    if ((((v_cam_flags & 1) == 0) || ((v_cam_flags & 8) != 0)) ||
       ((DAT_00d5bd != '\0' ||
        ((v_cam_ex_pwm_duty <= (ushort)c_cam_sol_diag_lo * 0x100 ||
         ((ushort)c_cam_sol_diag_hi * 0x100 <= v_cam_ex_pwm_duty)))))) {
      uVar3 = 0;
    }
    else {
      uVar3 = 0x10;
      if ((DAT_00f974 & 0x8000) != 0) {
        if ((DAT_00f968 & 0x8000) == 0) {
          if ((DAT_00f96c & 0x8000) == 0) {
            if ((DAT_00f970 & 0x8000) != 0) {
              uVar3 = 0x14;
              DAT_00f970 = DAT_00f970 & 0x7fff;
            }
          }
          else {
            uVar3 = 0x12;
            DAT_00f96c = DAT_00f96c & 0x7fff;
          }
        }
        else {
          uVar3 = 0x11;
          DAT_00f968 = DAT_00f968 & 0x7fff;
        }
      }
    }
    cam_ex_sol_fault_rep(uVar3);
  }
  return;
}


/* ---- disassembly ----
0be6ee  mov r12,#0x9c32
0be6f2  movbz r13,0xc1e1
0be6f6  movbz r14,0xcd3a
0be6fa  calls 0x0a4084
0be6fe  cmpb RL4,#0x0
0be700  bmovn 0xff10.0x6,0xff10.0x3
0be704  bmov 0xfd50.0x0,0xff10.0x6
0be708  movb RL1,0xd40c
0be70c  jmpa cc_NE,0x0be794
0be710  subb 0xd4fc,0xff1e
0be714  jnb 0xfd50.0x0,0x0be78a
0be718  jb 0xfd50.0x2,0x0be78a
0be71c  movb RL2,0xd489
0be720  jmpa cc_NE,0x0be78a
0be724  movbz r12,0x1de
0be728  shl r12,#0x8
0be72a  cmp r12,0xd4c6
0be72e  jmpr cc_NC,0x0be78a
0be730  movbz r12,0x1dd
0be734  shl r12,#0x8
0be736  cmp r12,0xd4c6
0be73a  jmpr cc_ULE,0x0be78a
0be73c  movb RL1,#0x10
0be740  mov r12,0xf974
0be744  jnb r12.0xd,0x0be78c
0be748  mov r12,0xf968
0be74c  jnb r12.0xd,0x0be75e
0be750  movb RL1,#0x11
0be754  mov r12,#0xdfff
0be758  and 0xf968,r12
0be75c  jmpr cc_UC,0x0be78c
0be75e  LAB_0be75e: mov r12,0xf96c
0be762  jnb r12.0xd,0x0be774
0be766  movb RL1,#0x12
0be76a  mov r12,#0xdfff
0be76e  and 0xf96c,r12
0be772  jmpr cc_UC,0x0be78c
0be774  LAB_0be774: mov r12,0xf970
0be778  jnb r12.0xd,0x0be78c
0be77c  movb RL1,#0x14
0be780  mov r12,#0xdfff
0be784  and 0xf970,r12
0be788  jmpr cc_UC,0x0be78c
0be78a  LAB_0be78a: movb RL1,#0x0
0be78c  LAB_0be78c: mov r1,r1
0be78e  movbz r12,RL1
0be790  calls 0x0be822
0be794  LAB_0be794: movb RL1,0xd540
0be798  jmpa cc_NE,0x0be820
0be79c  subb 0xd630,0xff1e
0be7a0  jnb 0xfd50.0x0,0x0be816
0be7a4  jb 0xfd50.0x3,0x0be816
0be7a8  movb RL2,0xd5bd
0be7ac  jmpa cc_NE,0x0be816
0be7b0  movbz r12,0x1de
0be7b4  shl r12,#0x8
0be7b6  cmp r12,0xd5fa
0be7ba  jmpr cc_NC,0x0be816
0be7bc  movbz r12,0x1dd
0be7c0  shl r12,#0x8
0be7c2  cmp r12,0xd5fa
0be7c6  jmpr cc_ULE,0x0be816
0be7c8  movb RL1,#0x10
0be7cc  mov r12,0xf974
0be7d0  jnb r12.0xf,0x0be818
0be7d4  mov r12,0xf968
0be7d8  jnb r12.0xf,0x0be7ea
0be7dc  movb RL1,#0x11
0be7e0  mov r12,#0x7fff
0be7e4  and 0xf968,r12
0be7e8  jmpr cc_UC,0x0be818
0be7ea  LAB_0be7ea: mov r12,0xf96c
0be7ee  jnb r12.0xf,0x0be800
0be7f2  movb RL1,#0x12
0be7f6  mov r12,#0x7fff
0be7fa  and 0xf96c,r12
0be7fe  jmpr cc_UC,0x0be818
0be800  LAB_0be800: mov r12,0xf970
0be804  jnb r12.0xf,0x0be818
0be808  movb RL1,#0x14
0be80c  mov r12,#0x7fff
0be810  and 0xf970,r12
0be814  jmpr cc_UC,0x0be818
0be816  LAB_0be816: movb RL1,#0x0
0be818  LAB_0be818: mov r1,r1
0be81a  movbz r12,RL1
0be81c  calls 0x0be85e
0be820  LAB_0be820: rets
*/
