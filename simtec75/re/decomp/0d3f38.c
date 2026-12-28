// sys_config_cal_830 @ 0d3f38  (468 bytes)

/* decodes radiator fan config 0x70830/0x7082E/0x70832/0x70834 into FD76 bits, stage count 0xCBC1
   and relay pattern table 0xE680 */

void sys_config_cal_830(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  ushort uVar4;
  
  uVar2 = c_did_42 & 3;
  if (((uVar2 == 1) && ((DAT_00fd74 & 0x800) == 0)) || (uVar2 == 2)) {
    DAT_00fd76 = DAT_00fd76 & 0xfdff | 0x100;
  }
  else if (uVar2 == 3) {
    DAT_00fd76 = DAT_00fd76 & 0xfdff | 0x300;
  }
  else {
    DAT_00fd76 = DAT_00fd76 & 0xfcff;
  }
  if (((c_did_42 & 0xc) == 4) && ((DAT_00fd76 & 0x200) == 0)) {
    DAT_00fd76 = DAT_00fd76 | 2;
  }
  else {
    DAT_00fd76 = DAT_00fd76 & 0xfffd;
  }
  if ((DAT_00fd74 & 0x800) == 0) {
    DAT_00fd76 = DAT_00fd76 & 0xffbf;
  }
  else {
    DAT_00fd76 = DAT_00fd76 | 0x40;
  }
  if ((c_did_42 & 0x20) == 0) {
    DAT_00fd76 = DAT_00fd76 & 0xff7f;
  }
  else {
    DAT_00fd76 = DAT_00fd76 | 0x80;
  }
  bVar3 = (byte)(c_did_42 >> 8);
  if ((DAT_00fd74 & 0x800) == 0) {
    v_fan_stage_max = bVar3 >> 4 & 3;
  }
  else {
    v_fan_stage_max = bVar3 >> 6;
  }
  if (v_fan_stage_max == 0) {
    v_fan_stage_max = 4;
  }
  uVar2 = DAT_00fd76 & 0xffc3;
  uVar4 = DAT_00fd76 & 0x100;
  DAT_00fd76 = uVar2;
  if (uVar4 != 0) {
    v_fan_stage_tab = 0;
    uVar4 = 1;
    uVar2 = v_fan_stage_max + 3;
    if (v_fan_stage_max != 0xfffd) {
      do {
        if (v_fan_stage_max < uVar4) {
          bVar3 = (byte)(c_fan_afterrun_cfg >> 8);
          if (uVar2 == uVar4) {
            if ((DAT_00fd74 & 0x800) == 0) {
              (&v_fan_stage_tab)[uVar4 << 1] =
                   (byte)c_fan_afterrun_cfg & 0xf | (byte)(c_fan_afterrun_cfg >> 4) & 0xf;
            }
            else {
              (&v_fan_stage_tab)[uVar4 << 1] = bVar3 & 0xf | bVar3 >> 4;
            }
          }
          else if (v_fan_stage_max + 2 == uVar4) {
            if ((DAT_00fd74 & 0x800) == 0) {
              (&v_fan_stage_tab)[uVar4 << 1] = (byte)(c_fan_afterrun_cfg >> 4) & 0xf;
            }
            else {
              (&v_fan_stage_tab)[uVar4 << 1] = bVar3 >> 4;
            }
          }
          else if ((DAT_00fd74 & 0x800) == 0) {
            (&v_fan_stage_tab)[uVar4 << 1] = (byte)c_fan_afterrun_cfg & 0xf;
          }
          else {
            (&v_fan_stage_tab)[uVar4 << 1] = bVar3 & 0xf;
          }
        }
        else if ((DAT_00fd74 & 0x800) == 0) {
          (&v_fan_stage_tab)[uVar4 << 1] = (byte)(c_fan_relays_a >> uVar4 * 4 + -4) & 0xf;
        }
        else {
          (&v_fan_stage_tab)[uVar4 << 1] = (byte)(c_fan_relays_b >> uVar4 * 4 + -4) & 0xf;
        }
        uVar1 = (short)&ax_mon_ign_eff_a + uVar4 * 2;
        if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 1) != 0) {
          DAT_00fd76 = DAT_00fd76 | 4;
        }
        if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 2) != 0) {
          DAT_00fd76 = DAT_00fd76 | 8;
        }
        if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 4) != 0) {
          DAT_00fd76 = DAT_00fd76 | 0x10;
        }
        if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 8) != 0) {
          DAT_00fd76 = DAT_00fd76 | 0x20;
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 <= uVar2);
    }
    cool_fan_fault_mask();
  }
  return;
}


/* ---- disassembly ----
0d3f38  mov r12,0x830
0d3f3c  and r12,#0x3
0d3f3e  bclr 0xfd76.0x9
0d3f40  cmp r12,#0x1
0d3f42  jmpr cc_NE,0x0d3f48
0d3f44  jnb 0xfd74.0xb,0x0d3f4c
0d3f48  LAB_0d3f48: cmp r12,#0x2
0d3f4a  jmpr cc_NE,0x0d3f50
0d3f4c  LAB_0d3f4c: bset 0xfd76.0x8
0d3f4e  jmpr cc_UC,0x0d3f5c
0d3f50  LAB_0d3f50: cmp r12,#0x3
0d3f52  jmpr cc_NE,0x0d3f5a
0d3f54  bset 0xfd76.0x8
0d3f56  bset 0xfd76.0x9
0d3f58  jmpr cc_UC,0x0d3f5c
0d3f5a  LAB_0d3f5a: bclr 0xfd76.0x8
0d3f5c  LAB_0d3f5c: mov r12,0x830
0d3f60  and r12,#0xc
0d3f64  cmp r12,#0x4
0d3f66  jmpr cc_NE,0x0d3f70
0d3f68  jb 0xfd76.0x9,0x0d3f70
0d3f6c  bset 0xfd76.0x1
0d3f6e  jmpr cc_UC,0x0d3f72
0d3f70  LAB_0d3f70: bclr 0xfd76.0x1
0d3f72  LAB_0d3f72: jnb 0xfd74.0xb,0x0d3f7a
0d3f76  bset 0xfd76.0x6
0d3f78  jmpr cc_UC,0x0d3f7c
0d3f7a  LAB_0d3f7a: bclr 0xfd76.0x6
0d3f7c  LAB_0d3f7c: mov r12,0x830
0d3f80  jnb r12.0x5,0x0d3f88
0d3f84  bset 0xfd76.0x7
0d3f86  jmpr cc_UC,0x0d3f8a
0d3f88  LAB_0d3f88: bclr 0xfd76.0x7
0d3f8a  LAB_0d3f8a: jnb 0xfd74.0xb,0x0d3f9e
0d3f8e  mov r12,0x830
0d3f92  shr r12,#0xe
0d3f94  and r12,#0x3
0d3f96  mov r1,r12
0d3f98  movb 0xcbc1,RL1
0d3f9c  jmpr cc_UC,0x0d3fac
0d3f9e  LAB_0d3f9e: mov r12,0x830
0d3fa2  shr r12,#0xc
0d3fa4  and r12,#0x3
0d3fa6  mov r1,r12
0d3fa8  movb 0xcbc1,RL1
0d3fac  LAB_0d3fac: movb RL1,0xcbc1
0d3fb0  jmpr cc_NE,0x0d3fb8
0d3fb2  movb RL2,#0x4
0d3fb4  movb 0xcbc1,RL2
0d3fb8  LAB_0d3fb8: bclr 0xfd76.0x5
0d3fba  bclr 0xfd76.0x4
0d3fbc  bclr 0xfd76.0x3
0d3fbe  bclr 0xfd76.0x2
0d3fc0  jb 0xfd76.0x8,0x0d3fc8
0d3fc4  jmpa cc_UC,0x0d410a
0d3fc8  LAB_0d3fc8: movb 0xe680,0xff1c
0d3fcc  mov r12,#0x1
0d3fce  movbz r14,0xcbc1
0d3fd2  add r14,#0x3
0d3fd4  cmp r14,r12
0d3fd6  jmpa cc_C,0x0d4106
0d3fda  LAB_0d3fda: movbz r13,0xcbc1
0d3fde  cmp r12,r13
0d3fe0  jmpr cc_UGT,0x0d4022
0d3fe2  jnb 0xfd74.0xb,0x0d4004
0d3fe6  mov r13,r12
0d3fe8  shl r13,#0x2
0d3fea  sub r13,#0x4
0d3fec  mov r15,0x832
0d3ff0  shr r15,r13
0d3ff2  and r15,#0xf
0d3ff6  mov r1,r15
0d3ff8  mov r13,r12
0d3ffa  shl r13,#0x1
0d3ffc  movb [r13+#0xe680],RL1
0d4000  jmpa cc_UC,0x0d40d4
0d4004  LAB_0d4004: mov r13,r12
0d4006  shl r13,#0x2
0d4008  sub r13,#0x4
0d400a  mov r15,0x834
0d400e  shr r15,r13
0d4010  and r15,#0xf
0d4014  mov r1,r15
0d4016  mov r13,r12
0d4018  shl r13,#0x1
0d401a  movb [r13+#0xe680],RL1
0d401e  jmpa cc_UC,0x0d40d4
0d4022  LAB_0d4022: cmp r14,r12
0d4024  jmpr cc_NE,0x0d406e
0d4026  jnb 0xfd74.0xb,0x0d404e
0d402a  mov r13,0x82e
0d402e  shr r13,#0x8
0d4030  and r13,#0xf
0d4034  mov r15,0x82e
0d4038  shr r15,#0xc
0d403a  and r15,#0xf
0d403e  or r13,r15
0d4040  mov r1,r13
0d4042  mov r13,r12
0d4044  shl r13,#0x1
0d4046  movb [r13+#0xe680],RL1
0d404a  jmpa cc_UC,0x0d40d4
0d404e  LAB_0d404e: mov r13,0x82e
0d4052  and r13,#0xf
0d4056  mov r15,0x82e
0d405a  shr r15,#0x4
0d405c  and r15,#0xf
0d4060  or r13,r15
0d4062  mov r1,r13
0d4064  mov r13,r12
0d4066  shl r13,#0x1
0d4068  movb [r13+#0xe680],RL1
0d406c  jmpr cc_UC,0x0d40d4
0d406e  LAB_0d406e: movbz r13,0xcbc1
0d4072  add r13,#0x2
0d4074  cmp r13,r12
0d4076  jmpr cc_NE,0x0d40a8
0d4078  jnb 0xfd74.0xb,0x0d4092
0d407c  mov r13,0x82e
0d4080  shr r13,#0xc
0d4082  and r13,#0xf
0d4086  mov r1,r13
0d4088  mov r13,r12
0d408a  shl r13,#0x1
0d408c  movb [r13+#0xe680],RL1
0d4090  jmpr cc_UC,0x0d40d4
0d4092  LAB_0d4092: mov r13,0x82e
0d4096  shr r13,#0x4
0d4098  and r13,#0xf
0d409c  mov r1,r13
0d409e  mov r13,r12
0d40a0  shl r13,#0x1
0d40a2  movb [r13+#0xe680],RL1
0d40a6  jmpr cc_UC,0x0d40d4
0d40a8  LAB_0d40a8: jnb 0xfd74.0xb,0x0d40c2
0d40ac  mov r13,0x82e
0d40b0  shr r13,#0x8
0d40b2  and r13,#0xf
0d40b6  mov r1,r13
0d40b8  mov r13,r12
0d40ba  shl r13,#0x1
0d40bc  movb [r13+#0xe680],RL1
0d40c0  jmpr cc_UC,0x0d40d4
0d40c2  LAB_0d40c2: mov r13,0x82e
0d40c6  and r13,#0xf
0d40ca  mov r1,r13
0d40cc  mov r13,r12
0d40ce  shl r13,#0x1
0d40d0  movb [r13+#0xe680],RL1
0d40d4  LAB_0d40d4: mov r13,#0xe680
0d40d8  mov r15,r12
0d40da  shl r15,#0x1
0d40dc  add r13,r15
0d40de  movb RL1,[r13]
0d40e0  jnb r1.0x0,0x0d40e6
0d40e4  bset 0xfd76.0x2
0d40e6  LAB_0d40e6: movb RL1,[r13]
0d40e8  jnb r1.0x1,0x0d40ee
0d40ec  bset 0xfd76.0x3
0d40ee  LAB_0d40ee: movb RL1,[r13]
0d40f0  jnb r1.0x2,0x0d40f6
0d40f4  bset 0xfd76.0x4
0d40f6  LAB_0d40f6: movb RL1,[r13]
0d40f8  jnb r1.0x3,0x0d40fe
0d40fc  bset 0xfd76.0x5
0d40fe  LAB_0d40fe: add r12,#0x1
0d4100  cmp r14,r12
0d4102  jmpa cc_NC,0x0d3fda
0d4106  LAB_0d4106: calls 0x0b65d8
0d410a  LAB_0d410a: rets
*/
