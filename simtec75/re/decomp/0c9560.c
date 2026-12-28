// obd_simcond_match @ 0c9560  (226 bytes)

/* SAE J1979 similar-conditions check on 6-byte record R12 against drive-cycle envelope
   0xE33C..E33F: warmup state 0xCAF1, rpm within +-384 rpm (0x0C*32), load within +-19.5% (25/128)
   -> PSW.USR0 */

void obd_simcond_match(ushort param_1)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  
  if ((((v_obd_warmup_flags & 0x30) == 0x30) ||
      ((*(byte *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) & 0x40) == (v_obd_warmup_flags & 0x10)))
     || ((*(byte *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) & 0x40) != (v_obd_warmup_flags & 0x20))
     ) {
    bVar1 = lib_sub_sat_u8(*(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000),0xc);
    bVar2 = lib_add_sat_u8(*(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000),0xc);
    if (bVar1 < bVar2) {
      bVar1 = (byte)((ushort)*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) +
                     (ushort)*(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) >> 1);
      bVar2 = bVar1;
    }
    if ((bVar1 <= DAT_00e33e) && (v_obd_env_drive <= bVar2)) {
      uVar3 = lib_mul_u8_shr7_sat(*(char *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) -
                                  *(char *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000),0x19);
      bVar1 = lib_sub_sat_u8(*(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000),uVar3);
      bVar2 = lib_add_sat_u8(*(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000),uVar3);
      if (bVar1 < bVar2) {
        bVar1 = (byte)((ushort)*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) +
                       (ushort)*(byte *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) >> 1);
        bVar2 = bVar1;
      }
      if ((bVar1 <= DAT_00e33f) && (DAT_00e33d <= bVar2)) {
        PSW = PSW | 0x40;
        return;
      }
    }
  }
  PSW = PSW & 0xffbf;
  return;
}


/* ---- disassembly ----
0c9560  mov [-r0],r8
0c9562  mov [-r0],r7
0c9564  mov [-r0],r6
0c9566  mov r8,r12
0c9568  movb RL1,0xcaf1
0c956c  and r1,#0x30
0c9570  cmp r1,#0x30
0c9574  jmpr cc_EQ,0x0c95a0
0c9576  mov r12,r8
0c9578  add r12,#0x4
0c957a  movb RL1,[r12]
0c957c  and r1,#0x40
0c9580  movb RL2,0xcaf1
0c9584  and r2,#0x10
0c9588  cmp r1,r2
0c958a  jmpr cc_EQ,0x0c95a0
0c958c  movb RL1,[r12]
0c958e  and r1,#0x40
0c9592  movb RL2,0xcaf1
0c9596  and r2,#0x20
0c959a  cmp r1,r2
0c959c  jmpa cc_EQ,0x0c9638
0c95a0  LAB_0c95a0: movb RL6,[r8+#0x2]
0c95a4  movbz r12,RL6
0c95a6  mov r13,#0xc
0c95a8  calls 0x0a4e94
0c95ac  movb RL7,RL4
0c95ae  movb RL1,[r8]
0c95b0  movbz r12,RL1
0c95b2  mov r13,#0xc
0c95b4  calls 0x0a42ce
0c95b8  movb RL6,RL4
0c95ba  cmpb RL7,RL6
0c95bc  jmpr cc_NC,0x0c95d2
0c95be  movb RL7,[r8+#0x2]
0c95c2  movbz r7,RL7
0c95c4  mov r1,r8
0c95c6  movb RL1,[r1]
0c95c8  movbz r12,RL1
0c95ca  add r7,r12
0c95cc  shr r7,#0x1
0c95ce  movb RL6,RL7
0c95d0  movb RL7,RL6
0c95d2  LAB_0c95d2: cmpb RL7,0xe33e
0c95d6  jmpr cc_UGT,0x0c9638
0c95d8  cmpb RL6,0xe33c
0c95dc  jmpr cc_C,0x0c9638
0c95de  movb RL6,[r8+#0x3]
0c95e2  movb RL1,[r8+#0x1]
0c95e6  subb RL6,RL1
0c95e8  movbz r12,RL6
0c95ea  mov r13,#0x19
0c95ee  calls 0x0a4ae0
0c95f2  movb RL7,RL4
0c95f4  movb RL1,[r8+#0x3]
0c95f8  movbz r12,RL1
0c95fa  movbz r13,RL7
0c95fc  calls 0x0a4e94
0c9600  movb RL6,RL4
0c9602  movb RL1,[r8+#0x1]
0c9606  movbz r12,RL1
0c9608  movbz r13,RL7
0c960a  calls 0x0a42ce
0c960e  movb RL7,RL4
0c9610  cmpb RL6,RL7
0c9612  jmpr cc_NC,0x0c9628
0c9614  movb RL7,[r8+#0x3]
0c9618  movbz r7,RL7
0c961a  movb RL1,[r8+#0x1]
0c961e  movbz r8,RL1
0c9620  add r7,r8
0c9622  shr r7,#0x1
0c9624  movb RL6,RL7
0c9626  movb RL7,RL6
0c9628  LAB_0c9628: cmpb RL6,0xe33f
0c962c  jmpr cc_UGT,0x0c9638
0c962e  cmpb RL7,0xe33d
0c9632  jmpr cc_C,0x0c9638
0c9634  bset 0xff10.0x6
0c9636  jmpr cc_UC,0x0c963a
0c9638  LAB_0c9638: bclr 0xff10.0x6
0c963a  LAB_0c963a: mov r6,[r0+]
0c963c  mov r7,[r0+]
0c963e  mov r8,[r0+]
0c9640  rets
*/
