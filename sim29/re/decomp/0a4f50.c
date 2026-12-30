// can_tx_200_tq @ 0a4f50  (594 bytes)

/* CAN1 TX 0x200 (10 ms, 8B, table 0x912D0[0]): packs gear-ratio-scaled actual/min/driver torques
   (0xC968/6A/6C), fault bit 0xC966.0, 0x80, and abs(v_tq_loss 0xD376>>5) into 0xC938..0xC93F */

void can_tx_200_tq(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  short sVar3;
  byte bVar4;
  char cVar5;
  ushort uVar6;
  short sVar7;
  undefined4 uVar8;
  int iVar9;
  
  uVar6 = v_can_rx_flags_a;
  if ((uVar6 & 0x200) != 0) {
    uVar6 = v_can_rx_flags_c;
    if (((uVar6 & 4) == 0) && (uVar6 = v_mon_flags_fd2c, (uVar6 & 0x40) == 0)) {
      uVar6 = v_sys_cfg_flags;
      if ((uVar6 & 8) == 0) {
        uVar1 = v_gbox_ratio_nom;
        DAT_00c964 = uVar1;
      }
      else {
        sVar7 = v_can_tcm_gear_ratio;
        if ((sVar7 == 0xfff) || (cVar5 = DAT_00e0bb, cVar5 == -1)) {
          DAT_00c964 = 0xffff;
        }
        else {
          uVar1 = v_can_tcm_gear_ratio;
          uVar2 = DAT_00e0bb;
          uVar6 = lib_muldiv_u16_rnd_sat(uVar1,uVar2,100);
          if (uVar6 < 10) {
            DAT_00c964 = 10;
          }
          else if (uVar6 < 500) {
            DAT_00c964 = uVar6;
          }
          else {
            DAT_00c964 = 499;
          }
        }
      }
      sVar7 = DAT_00c8d4;
      sVar3 = v_tq_gbox_loss;
      uVar8 = lib_add_sat_s32(sVar7 >> 0xf,sVar3 >> 0xf);
      uVar1 = DAT_00c964;
      iVar9 = lib_mul_s32_u16_sat((short)uVar8,(short)((uint)uVar8 >> 0x10),uVar1);
      uVar8 = lib_add_sat_s32((short)(iVar9 >> 5),(short)((uint)(iVar9 >> 5) >> 0x10),0x4240,0xf);
      uVar6 = lib_div_s32_u16_rnd_u16((short)uVar8,(short)((uint)uVar8 >> 0x10),100);
      if (0x7fff < uVar6) {
        uVar6 = 0x7fff;
      }
      v_can_tx_tq_act = uVar6;
      sVar3 = v_tq_min;
      sVar7 = v_tq_gbox_loss;
      uVar8 = lib_add_sat_s32(sVar3 >> 0xf,sVar7 >> 0xf);
      uVar1 = DAT_00c964;
      iVar9 = lib_mul_s32_u16_sat((short)uVar8,(short)((uint)uVar8 >> 0x10),uVar1);
      uVar8 = lib_add_sat_s32((short)(iVar9 >> 5),(short)((uint)(iVar9 >> 5) >> 0x10),0x4240,0xf);
      uVar6 = lib_div_s32_u16_rnd_u16((short)uVar8,(short)((uint)uVar8 >> 0x10),100);
      if (0x7fff < uVar6) {
        uVar6 = 0x7fff;
      }
      v_can_tx_tq_min = uVar6;
      uVar1 = v_tq_can_net_curr;
      sVar7 = v_tq_gbox_loss;
      uVar8 = lib_add_sat_s32(uVar1,0,sVar7 >> 0xf);
      uVar1 = DAT_00c964;
      iVar9 = lib_mul_s32_u16_sat((short)uVar8,(short)((uint)uVar8 >> 0x10),uVar1);
      uVar8 = lib_add_sat_s32((short)(iVar9 >> 5),(short)((uint)(iVar9 >> 5) >> 0x10),0x4240,0xf);
      uVar6 = lib_div_s32_u16_rnd_u16((short)uVar8,(short)((uint)uVar8 >> 0x10),100);
      if (0x7fff < uVar6) {
        uVar6 = 0x7fff;
      }
      v_can_tx_tq_drv = uVar6;
      uVar6 = v_can_tx_flags;
      v_can_tx_flags = uVar6 & 0xfffe;
    }
    else {
      v_can_tx_tq_act = 0x7fff;
      v_can_tx_tq_min = 0;
      v_can_tx_tq_drv = 0x7fff;
      uVar6 = v_can_tx_flags;
      v_can_tx_flags = uVar6 | 1;
      DAT_00c964 = 0xffff;
    }
  }
  uVar1 = v_can_tx_tq_act;
  bVar4 = (byte)((ushort)uVar1 >> 8) & 0x7f;
  uVar6 = v_can_tx_flags;
  if ((uVar6 & 1) != 0) {
    bVar4 = bVar4 | 0x80;
  }
  DAT_00c938 = bVar4;
  uVar2 = v_can_tx_tq_act._0_1_;
  DAT_00c939 = uVar2;
  uVar1 = v_can_tx_tq_min;
  DAT_00c93a = (char)((ushort)uVar1 >> 8);
  uVar2 = v_can_tx_tq_min._0_1_;
  DAT_00c93b = uVar2;
  uVar1 = v_can_tx_tq_drv;
  DAT_00c93c = (char)((ushort)uVar1 >> 8);
  uVar2 = v_can_tx_tq_drv._0_1_;
  DAT_00c93d = uVar2;
  DAT_00c93e = 0x80;
  sVar7 = v_tq_loss;
  sVar7 = sVar7 >> 5;
  if (sVar7 < 0) {
    sVar7 = -sVar7;
  }
  cVar5 = lib_u16_to_u8_sat(sVar7,bVar4);
  DAT_00c93f = cVar5;
  if (cVar5 == -1) {
    DAT_00c93f = 0xfe;
  }
  return;
}


/* ---- disassembly ----
0a4f50  mov [-r0],r9
0a4f52  mov [-r0],r8
0a4f54  mov [-r0],r7
0a4f56  mov [-r0],r6
0a4f58  sub r0,#0x2
0a4f5a  mov r4,0xc946
0a4f5e  jb r4.0x9,0x0a4f66
0a4f62  jmpa cc_UC,0x0a5116
0a4f66  LAB_0a4f66: mov r5,0xc94a
0a4f6a  jnb r5.0x2,0x0a4f72
0a4f6e  jmpa cc_UC,0x0a50f8
0a4f72  LAB_0a4f72: jnb 0xfd2c.0x6,0x0a4f7a
0a4f76  jmpa cc_UC,0x0a50f8
0a4f7a  LAB_0a4f7a: jnb 0xfdf4.0x3,0x0a4fce
0a4f7e  mov r2,0xc96e
0a4f82  cmp r2,#0xfff
0a4f86  jmpr cc_EQ,0x0a4f92
0a4f88  movb RL4,0xe0bb
0a4f8c  cmpb RL4,#0xff
0a4f90  jmpr cc_NE,0x0a4f98
0a4f92  LAB_0a4f92: mov 0xc964,0xff1e
0a4f96  jmpr cc_UC,0x0a4fd6
0a4f98  LAB_0a4f98: mov r12,0xc96e
0a4f9c  movbz r13,0xe0bb
0a4fa0  mov r14,#0x64
0a4fa4  calls 0x098794
0a4fa8  mov r8,r4
0a4faa  cmp r8,#0xa
0a4fae  jmpr cc_NC,0x0a4fb8
0a4fb0  mov r4,#0xa
0a4fb2  mov 0xc964,r4
0a4fb6  jmpr cc_UC,0x0a4fd6
0a4fb8  LAB_0a4fb8: cmp r8,#0x1f3
0a4fbc  jmpr cc_ULE,0x0a4fc8
0a4fbe  mov r4,#0x1f3
0a4fc2  mov 0xc964,r4
0a4fc6  jmpr cc_UC,0x0a4fd6
0a4fc8  LAB_0a4fc8: mov 0xc964,r8
0a4fcc  jmpr cc_UC,0x0a4fd6
0a4fce  LAB_0a4fce: mov r4,0xd33a
0a4fd2  mov 0xc964,r4
0a4fd6  LAB_0a4fd6: mov r12,0xc8d4
0a4fda  mov r13,r12
0a4fdc  ashr r13,#0xf
0a4fde  mov r14,0xd340
0a4fe2  mov r15,r14
0a4fe4  ashr r15,#0xf
0a4fe6  calls 0x098480
0a4fea  mov r12,r4
0a4fec  mov r13,r5
0a4fee  mov r14,0xc964
0a4ff2  calls 0x098d44
0a4ff6  mov r6,r4
0a4ff8  mov r7,r5
0a4ffa  mov r4,r7
0a4ffc  shr r6,#0x5
0a4ffe  ashr r7,#0x5
0a5000  shl r4,#0xb
0a5002  or r6,r4
0a5004  mov r12,r6
0a5006  mov r13,r7
0a5008  mov r14,#0x4240
0a500c  mov r15,#0xf
0a500e  calls 0x098480
0a5012  mov r12,r4
0a5014  mov r13,r5
0a5016  mov r14,#0x64
0a501a  calls 0x098860
0a501e  mov r8,r4
0a5020  cmp r8,#0x7fff
0a5024  jmpr cc_ULE,0x0a502e
0a5026  jmpr cc_UC,0x0a5028
0a5028  LAB_0a5028: mov r4,#0x7fff
0a502c  jmpr cc_UC,0x0a5030
0a502e  LAB_0a502e: mov r4,r8
0a5030  LAB_0a5030: mov 0xc968,r4
0a5034  mov r12,0xd3a2
0a5038  mov r13,r12
0a503a  ashr r13,#0xf
0a503c  mov r14,0xd340
0a5040  mov r15,r14
0a5042  ashr r15,#0xf
0a5044  calls 0x098480
0a5048  mov r12,r4
0a504a  mov r13,r5
0a504c  mov r14,0xc964
0a5050  calls 0x098d44
0a5054  mov r6,r4
0a5056  mov r7,r5
0a5058  mov r4,r7
0a505a  shr r6,#0x5
0a505c  ashr r7,#0x5
0a505e  shl r4,#0xb
0a5060  or r6,r4
0a5062  mov r12,r6
0a5064  mov r13,r7
0a5066  mov r14,#0x4240
0a506a  mov r15,#0xf
0a506c  calls 0x098480
0a5070  mov r12,r4
0a5072  mov r13,r5
0a5074  mov r14,#0x64
0a5078  calls 0x098860
0a507c  mov r8,r4
0a507e  cmp r8,#0x7fff
0a5082  jmpr cc_ULE,0x0a508c
0a5084  jmpr cc_UC,0x0a5086
0a5086  LAB_0a5086: mov r4,#0x7fff
0a508a  jmpr cc_UC,0x0a508e
0a508c  LAB_0a508c: mov r4,r8
0a508e  LAB_0a508e: mov 0xc96a,r4
0a5092  mov r12,0xd466
0a5096  mov r13,#0x0
0a5098  mov r14,0xd340
0a509c  mov r15,r14
0a509e  ashr r15,#0xf
0a50a0  calls 0x098480
0a50a4  mov r12,r4
0a50a6  mov r13,r5
0a50a8  mov r14,0xc964
0a50ac  calls 0x098d44
0a50b0  mov r6,r4
0a50b2  mov r7,r5
0a50b4  mov r4,r7
0a50b6  shr r6,#0x5
0a50b8  ashr r7,#0x5
0a50ba  shl r4,#0xb
0a50bc  or r6,r4
0a50be  mov r12,r6
0a50c0  mov r13,r7
0a50c2  mov r14,#0x4240
0a50c6  mov r15,#0xf
0a50c8  calls 0x098480
0a50cc  mov r12,r4
0a50ce  mov r13,r5
0a50d0  mov r14,#0x64
0a50d4  calls 0x098860
0a50d8  mov r8,r4
0a50da  cmp r8,#0x7fff
0a50de  jmpr cc_ULE,0x0a50e8
0a50e0  jmpr cc_UC,0x0a50e2
0a50e2  LAB_0a50e2: mov r4,#0x7fff
0a50e6  jmpr cc_UC,0x0a50ea
0a50e8  LAB_0a50e8: mov r4,r8
0a50ea  LAB_0a50ea: mov 0xc96c,r4
0a50ee  mov r5,#0xfffe
0a50f2  and 0xc966,r5
0a50f6  jmpr cc_UC,0x0a5116
0a50f8  LAB_0a50f8: mov r4,#0x7fff
0a50fc  mov 0xc968,r4
0a5100  mov 0xc96a,0xff1c
0a5104  mov r5,#0x7fff
0a5108  mov 0xc96c,r5
0a510c  mov r2,#0x1
0a510e  or 0xc966,r2
0a5112  mov 0xc964,0xff1e
0a5116  LAB_0a5116: mov r4,0xc968
0a511a  shr r4,#0x8
0a511c  and r4,#0x7f
0a5120  movb [r0],RL4
0a5122  mov r4,0xc966
0a5126  jnb r4.0x0,0x0a5132
0a512a  movb RL4,[r0]
0a512c  orb RL4,#0x80
0a5130  movb [r0],RL4
0a5132  LAB_0a5132: movb RL4,[r0]
0a5134  movb 0xc938,RL4
0a5138  movb RL5,0xc968
0a513c  movb 0xc939,RL5
0a5140  mov r4,0xc96a
0a5144  shr r4,#0x8
0a5146  movb 0xc93a,RL4
0a514a  movb RL3,0xc96a
0a514e  movb 0xc93b,RL3
0a5152  mov r4,0xc96c
0a5156  shr r4,#0x8
0a5158  movb 0xc93c,RL4
0a515c  movb RL2,0xc96c
0a5160  movb 0xc93d,RL2
0a5164  movb RL1,#0x80
0a5168  movb 0xc93e,RL1
0a516c  mov r9,0xd376
0a5170  ashr r9,#0x5
0a5172  cmp r9,#0x0
0a5174  jmpr cc_SGE,0x0a517e
0a5176  jmpr cc_UC,0x0a5178
0a5178  LAB_0a5178: mov r12,r9
0a517a  neg r12
0a517c  jmpr cc_UC,0x0a5180
0a517e  LAB_0a517e: mov r12,r9
0a5180  LAB_0a5180: calls 0x098fac
0a5184  movb 0xc93f,RL4
0a5188  cmpb RL4,#0xfe
0a518c  jmpr cc_ULE,0x0a5196
0a518e  movb RL5,#0xfe
0a5192  movb 0xc93f,RL5
0a5196  LAB_0a5196: add r0,#0x2
0a5198  mov r6,[r0+]
0a519a  mov r7,[r0+]
0a519c  mov r8,[r0+]
0a519e  mov r9,[r0+]
0a51a0  rets
*/
