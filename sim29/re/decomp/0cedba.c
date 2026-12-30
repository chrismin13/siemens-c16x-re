// lam_o2_down_dfco_rise_sm @ 0cedba  (404 bytes)

/* Called by 0ce988: 3-state SM measuring downstream O2 lean-to-rich recovery voltage after DFCO
   exit vs 0xF219E over air integrals 0xD034/36 -> DTC 0x75 */

ushort lam_o2_down_dfco_rise_sm(undefined2 param_1)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  short unaff_r7;
  ushort uVar6;
  short unaff_r9;
  
  uVar6 = 0x10;
  if ((char)param_1 == '\0') {
    unaff_r9 = -0x31d8;
    unaff_r7 = -0x3caa;
  }
  uVar2 = unaff_r9 + 0x1be;
  cVar1 = *(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
  if (cVar1 == '\x01') {
    uVar3 = v_eng_state_flags;
    if ((uVar3 & 0x2000) != 0) {
      *(undefined2 *)((uint3)(unaff_r9 + 0x1bcU & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(unaff_r9 + 0x1b6U & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = 2;
    }
  }
  else if (cVar1 == '\x02') {
    uVar3 = v_eng_state_flags;
    if ((uVar3 & 0x2000) == 0) {
      *(ushort *)((uint3)(unaff_r9 + 0x1a6U & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(unaff_r9 + 0x1a6U & 0x3fff) + 0xf0000) & 0xffbf;
      *(undefined2 *)((uint3)(unaff_r9 + 0x1b6U & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(unaff_r9 + 0xb8U & 0x3fff) + 0xf0000);
      *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = 4;
    }
  }
  else if (cVar1 == '\x04') {
    uVar3 = v_eng_state_flags;
    if ((uVar3 & 0x2000) == 0) {
      uVar3 = v_lam_cat_o2_dfco_int;
      if ((DAT_0f1b84 < uVar3) &&
         ((*(ushort *)((uint3)(unaff_r9 + 0x1a6U & 0x3fff) + 0xf0000) & 0x40) == 0)) {
        uVar5 = lib_sub_sat_u16(*(undefined2 *)((uint3)(unaff_r9 + 0xb8U & 0x3fff) + 0xf0000),
                                *(undefined2 *)((uint3)(unaff_r9 + 0x1b6U & 0x3fff) + 0xf0000),
                                param_1);
        *(undefined2 *)((uint3)(unaff_r9 + 0x1bcU & 0x3fff) + 0xf0000) = uVar5;
        if (*(ushort *)((uint3)(unaff_r9 + 0x1bcU & 0x3fff) + 0xf0000) < DAT_0f219e) {
          uVar3 = DAT_00d036;
          if (DAT_0f1b76 < uVar3) {
            *(ushort *)((uint3)(unaff_r9 + 0x1a6U & 0x3fff) + 0xf0000) =
                 *(ushort *)((uint3)(unaff_r9 + 0x1a6U & 0x3fff) + 0xf0000) | 0x40;
            uVar4 = lib_add_sat_u8(*(undefined1 *)((uint3)(unaff_r9 + 0x1b8U & 0x3fff) + 0xf0000),
                                   DAT_0f1906);
            *(undefined1 *)((uint3)(unaff_r9 + 0x1b8U & 0x3fff) + 0xf0000) = uVar4;
            uVar5 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r9 + 0x1baU & 0x3fff) + 0xf0000),1
                                   );
            *(undefined2 *)((uint3)(unaff_r9 + 0x1baU & 0x3fff) + 0xf0000) = uVar5;
            *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = 1;
          }
        }
        else {
          uVar5 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r9 + 0x1baU & 0x3fff) + 0xf0000),1);
          *(undefined2 *)((uint3)(unaff_r9 + 0x1baU & 0x3fff) + 0xf0000) = uVar5;
          *(ushort *)((uint3)(unaff_r9 + 0x1a6U & 0x3fff) + 0xf0000) =
               *(ushort *)((uint3)(unaff_r9 + 0x1a6U & 0x3fff) + 0xf0000) | 0x40;
          uVar4 = lib_sub_sat_u8(*(undefined1 *)((uint3)(unaff_r9 + 0x1b8U & 0x3fff) + 0xf0000),1);
          *(undefined1 *)((uint3)(unaff_r9 + 0x1b8U & 0x3fff) + 0xf0000) = uVar4;
          *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = 1;
        }
      }
      if (DAT_0f1910 < *(ushort *)((uint3)(unaff_r9 + 0x1baU & 0x3fff) + 0xf0000)) {
        uVar6 = 0x30;
      }
      if (DAT_0f1909 <= *(byte *)((uint3)(unaff_r9 + 0x1b8U & 0x3fff) + 0xf0000)) {
        *(undefined2 *)((uint3)(unaff_r7 + 2U & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(unaff_r9 + 0x1bcU & 0x3fff) + 0xf0000);
        uVar6 = uVar6 | 100;
      }
      if (*(char *)((uint3)(unaff_r9 + 0x1b8U & 0x3fff) + 0xf0000) == '\0') {
        *(undefined2 *)((uint3)(unaff_r7 + 2U & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(unaff_r9 + 0x1bcU & 0x3fff) + 0xf0000);
        uVar6 = uVar6 | 0x80;
      }
    }
    else {
      *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = 1;
    }
  }
  else {
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = 1;
  }
  return uVar6;
}


/* ---- disassembly ----
0cedba  mov [-r0],r12
0cedbc  mov [-r0],r9
0cedbe  mov [-r0],r8
0cedc0  mov [-r0],r7
0cedc2  mov [-r0],r6
0cedc4  mov r8,#0x10
0cedc8  mov r4,r12
0cedca  cmpb RL4,#0x0
0cedcc  jmpr cc_NE,0x0cedd6
0cedce  mov r9,#0xce28
0cedd2  mov r7,#0xc356
0cedd6  LAB_0cedd6: mov r6,r9
0cedd8  add r6,#0x1be
0ceddc  movb RL4,[r6]
0cedde  cmpb RL4,#0x1
0cede0  jmpr cc_EQ,0x0cedee
0cede2  cmpb RL4,#0x2
0cede4  jmpr cc_EQ,0x0cee08
0cede6  cmpb RL4,#0x4
0cede8  jmpr cc_EQ,0x0cee2e
0cedea  jmpa cc_UC,0x0cef3c
0cedee  LAB_0cedee: jb 0xfd30.0xd,0x0cedf6
0cedf2  jmpa cc_UC,0x0cef40
0cedf6  LAB_0cedf6: mov r4,#0x0
0cedf8  mov [r9+#0x1bc],r4
0cedfc  mov [r9+#0x1b6],r4
0cee00  movb RL4,#0x2
0cee02  movb [r6],RL4
0cee04  jmpa cc_UC,0x0cef40
0cee08  LAB_0cee08: jnb 0xfd30.0xd,0x0cee10
0cee0c  jmpa cc_UC,0x0cef40
0cee10  LAB_0cee10: mov r4,r9
0cee12  add r4,#0x1a6
0cee16  mov r5,[r4]
0cee18  and r5,#0xffbf
0cee1c  mov [r4],r5
0cee1e  mov r4,[r9+#0xb8]
0cee22  mov [r9+#0x1b6],r4
0cee26  movb RL4,#0x4
0cee28  movb [r6],RL4
0cee2a  jmpa cc_UC,0x0cef40
0cee2e  LAB_0cee2e: jnb 0xfd30.0xd,0x0cee36
0cee32  jmpa cc_UC,0x0cef36
0cee36  LAB_0cee36: mov r4,0xd034
0cee3a  cmp r4,0x1b84
0cee3e  jmpr cc_ULE,0x0ceefa
0cee40  mov r5,r9
0cee42  add r5,#0x1a6
0cee46  mov r2,[r5]
0cee48  and r2,#0x40
0cee4c  cmp r2,#0x0
0cee4e  jmpr cc_NE,0x0ceefa
0cee50  mov r12,[r9+#0xb8]
0cee54  mov r13,[r9+#0x1b6]
0cee58  calls 0x09909e
0cee5c  mov r1,r9
0cee5e  add r1,#0x1bc
0cee62  mov [r1],r4
0cee64  mov r4,[r1]
0cee66  cmp r4,0x219e
0cee6a  jmpr cc_NC,0x0ceeba
0cee6c  mov r4,0xd036
0cee70  cmp r4,0x1b76
0cee74  jmpr cc_ULE,0x0ceefa
0cee76  mov r5,r9
0cee78  add r5,#0x1a6
0cee7c  mov r2,[r5]
0cee7e  or r2,#0x40
0cee82  mov [r5],r2
0cee84  mov r4,r9
0cee86  add r4,#0x1b8
0cee8a  movb RL5,[r4]
0cee8c  movbz r12,RL5
0cee8e  movbz r13,0x1906
0cee92  calls 0x09853e
0cee96  mov r5,r9
0cee98  add r5,#0x1b8
0cee9c  movb [r5],RL4
0cee9e  mov r4,r9
0ceea0  add r4,#0x1ba
0ceea4  mov r12,[r4]
0ceea6  mov r13,#0x1
0ceea8  calls 0x09854e
0ceeac  mov r5,r9
0ceeae  add r5,#0x1ba
0ceeb2  mov [r5],r4
0ceeb4  movb RL4,#0x1
0ceeb6  movb [r6],RL4
0ceeb8  jmpr cc_UC,0x0ceefa
0ceeba  LAB_0ceeba: mov r4,r9
0ceebc  add r4,#0x1ba
0ceec0  mov r12,[r4]
0ceec2  mov r13,#0x1
0ceec4  calls 0x09854e
0ceec8  mov r5,r9
0ceeca  add r5,#0x1ba
0ceece  mov [r5],r4
0ceed0  mov r4,r9
0ceed2  add r4,#0x1a6
0ceed6  mov r5,[r4]
0ceed8  or r5,#0x40
0ceedc  mov [r4],r5
0ceede  mov r4,r9
0ceee0  add r4,#0x1b8
0ceee4  movb RL5,[r4]
0ceee6  movbz r12,RL5
0ceee8  mov r13,#0x1
0ceeea  calls 0x099064
0ceeee  mov r5,r9
0ceef0  add r5,#0x1b8
0ceef4  movb [r5],RL4
0ceef6  movb RL4,#0x1
0ceef8  movb [r6],RL4
0ceefa  LAB_0ceefa: mov r4,[r9+#0x1ba]
0ceefe  cmp r4,0x1910
0cef02  jmpr cc_ULE,0x0cef08
0cef04  mov r8,#0x30
0cef08  LAB_0cef08: mov r1,r9
0cef0a  add r1,#0x1b8
0cef0e  movb RL4,[r1]
0cef10  cmpb RL4,0x1909
0cef14  jmpr cc_C,0x0cef22
0cef16  mov r4,[r9+#0x1bc]
0cef1a  mov [r7+#0x2],r4
0cef1e  or r8,#0x64
0cef22  LAB_0cef22: movb RL4,[r1]
0cef24  cmpb RL4,#0x0
0cef26  jmpr cc_NE,0x0cef40
0cef28  mov r4,[r9+#0x1bc]
0cef2c  mov [r7+#0x2],r4
0cef30  or r8,#0x80
0cef34  jmpr cc_UC,0x0cef40
0cef36  LAB_0cef36: movb RL4,#0x1
0cef38  movb [r6],RL4
0cef3a  jmpr cc_UC,0x0cef40
0cef3c  LAB_0cef3c: movb RL4,#0x1
0cef3e  movb [r6],RL4
0cef40  LAB_0cef40: mov r4,r8
0cef42  mov r6,[r0+]
0cef44  mov r7,[r0+]
0cef46  mov r8,[r0+]
0cef48  mov r9,[r0+]
0cef4a  add r0,#0x2
0cef4c  ret
*/
