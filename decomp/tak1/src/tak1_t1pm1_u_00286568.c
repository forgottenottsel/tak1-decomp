#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00380e38(s32, s32, s32);

void func_00286568(s32 a0, s32 a1)
{
  s32 a0_1 = 0;
  s32 a1_1 = 0;
  s32 a2 = 0;
  s32 s0 = 0;
  s32 s1 = 0;
  s32 v0 = 0;
  s32 v0_10 = 0;
  s32 v0_11 = 0;
  s32 v0_12 = 0;
  s32 v0_13 = 0;
  s32 v0_14 = 0;
  s32 v0_15 = 0;
  s32 v0_16 = 0;
  s32 v0_17 = 0;
  s32 v0_4 = 0;
  s32 v0_5 = 0;
  s32 v0_6 = 0;
  s32 v0_7 = 0;
  s32 v0_8 = 0;
  s32 v0_9 = 0;
  s32 v1 = 0;
  s32 v1_3 = 0;
  s32 v1_4 = 0;
  s32 v1_5 = 0;
  s32 v1_6 = 0;
  s32 v1_7 = 0;
  s32 v1_8 = 0;
  (void) a0_1;
  (void) a1_1;
  (void) a2;
  (void) s0;
  (void) s1;
  (void) v0;
  (void) v0_10;
  (void) v0_11;
  (void) v0_12;
  (void) v0_13;
  (void) v0_14;
  (void) v0_15;
  (void) v0_16;
  (void) v0_17;
  (void) v0_4;
  (void) v0_5;
  (void) v0_6;
  (void) v0_7;
  (void) v0_8;
  (void) v0_9;
  (void) v1;
  (void) v1_3;
  (void) v1_4;
  (void) v1_5;
  (void) v1_6;
  (void) v1_7;
  (void) v1_8;
  (void) a0;
  (void) a1;
  a2 = 4;
  s0 = a1;
  s1 = a0;
  a0_1 = s0;
  a1_1 = 0;
  v0 = av1_fn_00380e38(a0_1, a1_1, a2);
  v1 = 255;
  *((s8 *) PS2_PTR(s0 + 3)) = v1;
  switch ((u32) s1)
  {
    case 0:
      goto L_002865bc;

    case 1:
      goto L_002865c8;

    case 2:
      goto L_002865d4;

    case 3:
      goto L_002865e0;

    case 4:
      goto L_002865f0;

    case 5:
      goto L_00286600;

    case 6:
      goto L_00286608;

    case 7:
      goto L_0028661c;

    case 8:
      goto L_0028662c;

    case 9:
      goto L_00286640;

    case 10:
      goto L_00286654;

    case 11:
      goto L_00286668;

    case 12:
      goto L_00286680;

    case 13:
      goto L_00286698;

    case 14:
      goto L_002866a8;

    case 15:
      goto L_002866c4;

    case 16:
      goto L_002866d4;

    default:
      goto L_002866e4;

  }

  L_002865bc:
  ;

  ;
  v0_4 = 255;
  {
    int c22 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 0)) = v0_4;
    if (c22)
    {
      goto L_002866e4;
    }
  }
  L_002865c8:
  ;

  ;
  v0_5 = 255;
  {
    int c25 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 1)) = v0_5;
    if (c25)
    {
      goto L_002866e4;
    }
  }
  L_002865d4:
  ;

  ;
  v0_6 = 255;
  {
    int c28 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 2)) = v0_6;
    if (c28)
    {
      goto L_002866e4;
    }
  }
  L_002865e0:
  ;

  ;
  v0_7 = 255;
  *((s8 *) PS2_PTR(s0 + 1)) = v0_7;
  {
    int c32 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 2)) = v0_7;
    if (c32)
    {
      goto L_002866e4;
    }
  }
  L_002865f0:
  ;

  ;
  v0_8 = 255;
  *((s8 *) PS2_PTR(s0 + 0)) = v0_8;
  {
    int c36 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 2)) = v0_8;
    if (c36)
    {
      goto L_002866e4;
    }
  }
  L_00286600:
  ;

  ;
  {
    int c38 = 0 == 0;
    v0_9 = 255;
    if (c38)
    {
      goto L_00286610;
    }
  }
  L_00286608:
  ;

  ;
  v0_9 = 255;
  *((s8 *) PS2_PTR(s0 + 2)) = v0_9;
  L_00286610:
  ;

  ;
  *((s8 *) PS2_PTR(s0 + 0)) = v0_9;
  {
    int c43 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 1)) = v0_9;
    if (c43)
    {
      goto L_002866e4;
    }
  }
  L_0028661c:
  ;

  ;
  *((s8 *) PS2_PTR(s0 + 2)) = 0;
  *((s8 *) PS2_PTR(s0 + 0)) = 0;
  {
    int c47 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 1)) = 0;
    if (c47)
    {
      goto L_002866e4;
    }
  }
  L_0028662c:
  ;

  ;
  v1_3 = 255;
  v0_10 = 64;
  *((s8 *) PS2_PTR(s0 + 3)) = v0_10;
  {
    int c52 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 0)) = v1_3;
    if (c52)
    {
      goto L_002866e4;
    }
  }
  L_00286640:
  ;

  ;
  v1_4 = 255;
  v0_11 = 64;
  *((s8 *) PS2_PTR(s0 + 3)) = v0_11;
  {
    int c57 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 1)) = v1_4;
    if (c57)
    {
      goto L_002866e4;
    }
  }
  L_00286654:
  ;

  ;
  v1_5 = 255;
  v0_12 = 64;
  *((s8 *) PS2_PTR(s0 + 3)) = v0_12;
  {
    int c62 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 2)) = v1_5;
    if (c62)
    {
      goto L_002866e4;
    }
  }
  L_00286668:
  ;

  ;
  v1_6 = 255;
  v0_13 = 64;
  *((s8 *) PS2_PTR(s0 + 3)) = v0_13;
  *((s8 *) PS2_PTR(s0 + 1)) = v1_6;
  {
    int c68 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 2)) = v1_6;
    if (c68)
    {
      goto L_002866e4;
    }
  }
  L_00286680:
  ;

  ;
  v1_7 = 255;
  v0_14 = 64;
  *((s8 *) PS2_PTR(s0 + 3)) = v0_14;
  *((s8 *) PS2_PTR(s0 + 0)) = v1_7;
  {
    int c74 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 2)) = v1_7;
    if (c74)
    {
      goto L_002866e4;
    }
  }
  L_00286698:
  ;

  ;
  v1_8 = 255;
  v0_15 = 64;
  {
    int c78 = 0 == 0;
 do { *((s8 *) PS2_PTR(s0 + 3)) = v0_15; } while (0);
    if (c78)
    {
      goto L_002866b8;
    }
  }
  L_002866a8:
  ;

  ;
  v1_8 = 255;
  v0_16 = 64;
  *((s8 *) PS2_PTR(s0 + 3)) = v0_16;
  *((s8 *) PS2_PTR(s0 + 2)) = v1_8;
  L_002866b8:
  ;

  ;
  *((s8 *) PS2_PTR(s0 + 0)) = v1_8;
  {
    int c85 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 1)) = v1_8;
    if (c85)
    {
      goto L_002866e4;
    }
  }
  L_002866c4:
  ;

  ;
  v0_17 = 64;
  *((s8 *) PS2_PTR(s0 + 0)) = 0;
  {
    int c89 = 0 == 0;
    *((s8 *) PS2_PTR(s0 + 3)) = v0_17;
    if (c89)
    {
      goto L_002866dc;
    }
  }
  L_002866d4:
  ;

  ;
  *((s8 *) PS2_PTR(s0 + 3)) = 0;
  *((s8 *) PS2_PTR(s0 + 0)) = 0;
  L_002866dc:
  ;

  ;
  *((s8 *) PS2_PTR(s0 + 1)) = 0;
  *((s8 *) PS2_PTR(s0 + 2)) = 0;
  L_002866e4:
  ;

  ;
  return;
}
