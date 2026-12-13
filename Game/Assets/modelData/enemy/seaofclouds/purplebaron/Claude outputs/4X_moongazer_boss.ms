-- ============================================================
--  CUBE STRIKER  新ボス: ヨゾラオウ / Moongazer(4面)
--  3ds Max の「スクリプト → スクリプトの実行」で、このファイルを選ぶ
--  ・本体の底の中心が原点 (0,0,0)。実行の前に、シーンを空にする
--  ・位置はすべて「ピボット=底の中心」の座標(設計図と同じ)
--  ・材質は単色の標準マテリアル(名前 = 保存名)。画像は別に貼る
-- ============================================================
fn mkMat nm col = ( local m = standardMaterial name:nm diffuse:col; m.showInViewport = true; m )
fn mkBox nm mat d w h p = ( local b = box name:nm length:d width:w height:h pos:p; b.material = mat; b )
fn mkCone nm mat r h sd p = ( local c = cone name:nm radius1:r radius2:0 height:h sides:sd heightsegs:1 pos:p; c.material = mat; c )
fn mkCyl nm mat r h p = ( local c = cylinder name:nm radius:r height:h sides:24 pos:p; c.material = mat; c )
fn rotY o deg = ( in coordsys world rotate o (angleaxis deg [0,1,0]) )
fn rotX o deg = ( in coordsys world rotate o (angleaxis deg [1,0,0]) )
o = undefined

-- 材質
m_base = mkMat "gazer_base" (color 30 42 92)
m_moon = mkMat "gazer_moon" (color 255 243 176)
m_eye_white = mkMat "gazer_eye_white" (color 255 255 255)
m_eye = mkMat "gazer_eye" (color 0 0 0)
m_mouth = mkMat "gazer_mouth" (color 120 120 120)

-- 本体
o = mkBox "gazer_base_01" m_base 450 450 450 [0,0,0]

-- 月(三日月の元・薄黄)
o = mkCyl "gazer_moon_01" m_moon 140 20 [-40,-225,300]
rotX o 90

-- 三日月の欠け(本体色)
o = mkCyl "gazer_base_02" m_base 118 28 [5,-225,315]
rotX o 90

-- 星 ×5(ひし形・薄黄)
o = mkBox "gazer_moon_02" m_moon 20 50 50 [-312.32,0,362.32]
rotY o 45
o = mkBox "gazer_moon_03" m_moon 20 50 50 [317.68,0,412.32]
rotY o 45
o = mkBox "gazer_moon_04" m_moon 20 50 50 [-282.32,0,92.32]
rotY o 45
o = mkBox "gazer_moon_05" m_moon 20 50 50 [357.68,0,182.32]
rotY o 45
o = mkBox "gazer_moon_06" m_moon 20 50 50 [17.68,0,502.32]
rotY o 45

-- 目 ×2(白)
o = mkBox "gazer_eye_white_01" m_eye_white 15.75 60 60 [100,-232.88,70]
o = mkBox "gazer_eye_white_02" m_eye_white 15.75 60 60 [-100,-232.88,70]

-- 黒目 ×2
o = mkBox "gazer_eye_01" m_eye 20.25 28 28 [100,-235.12,85]
o = mkBox "gazer_eye_02" m_eye 20.25 28 28 [-100,-235.12,85]

-- 口(灰)
o = mkBox "gazer_mouth_01" m_mouth 15.75 140 30 [0,-232.88,20]

max views redraw
format "done\n"
