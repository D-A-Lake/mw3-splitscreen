# draw-glyphs.ps1: draws all button pictures of the mod, assets\glyphs\<pad>\*.png, and an overview of them. They are our own: plain shapes,
# nothing out of a game and no maker's symbols. A face button is one lit button of four in a diamond, cylinders seen at an angle, a direction one lit arm of a cross with arrows: the place
# says which one is meant, whatever is printed on the button. After it run tools/make-glyphs.sh, which puts them into the mod.
#   powershell -ExecutionPolicy Bypass -File tools\draw-glyphs.ps1
param([string]$to = (Join-Path $PSScriptRoot '..\assets\glyphs'))
Add-Type -AssemblyName System.Drawing
$to = [IO.Path]::GetFullPath($to)
function Get-Rgb($a, $v) { [Drawing.Color]::FromArgb($a, $v, $v, $v) }
$edge = Get-Rgb 215 12; $dark = Get-Rgb 225 90; $mid = Get-Rgb 235 120; $lit = Get-Rgb 255 255
$round = [Drawing.Drawing2D.LineJoin]::Round
function New-Round($x, $y, $w, $h, $r) {
  $p = New-Object Drawing.Drawing2D.GraphicsPath
  $d = 2 * $r
  $p.AddArc($x, $y, $d, $d, 180, 90); $p.AddArc($x + $w - $d, $y, $d, $d, 270, 90)
  $p.AddArc($x + $w - $d, $y + $h - $d, $d, $d, 0, 90); $p.AddArc($x, $y + $h - $d, $d, $d, 90, 90)
  $p.CloseFigure(); , $p
}
function New-Dot($x, $y, $r) { $p = New-Object Drawing.Drawing2D.GraphicsPath; $p.AddEllipse($x - $r, $y - $r, 2 * $r, 2 * $r); , $p }
function New-Poly($points) { $p = New-Object Drawing.Drawing2D.GraphicsPath; $p.AddPolygon([Drawing.PointF[]]@($points | ForEach-Object { New-Object Drawing.PointF $_[0], $_[1] })); , $p }
function Add-Shape($g, $path, $fill, $line = 8) {  # a dark edge around it, so that it can be seen on any ground
  $pen = New-Object Drawing.Pen $edge, $line; $pen.LineJoin = $round
  $g.DrawPath($pen, $path); $b = New-Object Drawing.SolidBrush $fill; $g.FillPath($b, $path); $pen.Dispose(); $b.Dispose()
}
function Add-Text($g, $s, $x, $y, $high, $fill, $most = 1000) {  # its capitals this high, their middle at x, y
  $p = New-Object Drawing.Drawing2D.GraphicsPath
  $p.AddString($s, (New-Object Drawing.FontFamily 'Arial'), 1, 100, (New-Object Drawing.PointF 0, 0), [Drawing.StringFormat]::GenericTypographic)
  $b = $p.GetBounds(); $k = $high / $b.Height; $kx = [Math]::Min($k, $most / $b.Width)
  $m = New-Object Drawing.Drawing2D.Matrix $kx, 0, 0, $k, ($x - ($b.X + $b.Width / 2) * $kx), ($y - ($b.Y + $b.Height / 2) * $k)
  $p.Transform($m); $br = New-Object Drawing.SolidBrush $fill; $g.FillPath($br, $p); $br.Dispose()
}
function Save-Picture($name, $w, $h, $draw) {
  $b = New-Object Drawing.Bitmap $w, $h; $g = [Drawing.Graphics]::FromImage($b); $g.SmoothingMode = 'AntiAlias'; $g.PixelOffsetMode = 'HighQuality'
  & $draw $g; $g.Dispose()
  $f = Join-Path $to $name; $null = New-Item -ItemType Directory -Force (Split-Path $f); $b.Save($f, [Drawing.Imaging.ImageFormat]::Png); $b.Dispose()
}
$at = @(64, 24), @(101, 50), @(64, 76), @(27, 50)  # up, right, down, left: the diamond leans back, as a controller lies in the hands
function New-Oval($x, $y, $rx, $ry) { $p = New-Object Drawing.Drawing2D.GraphicsPath; $p.AddEllipse($x - $rx, $y - $ry, 2 * $rx, 2 * $ry); , $p }
function Add-Button($g, $x, $y, $rx, $high, $low, $side, $top) {  # a cylinder seen from the front and above, with its shadow: not to be taken for a D-pad, which is flat
  $ry = $rx * 0.68; $foot = $y + $high
  foreach ($i in 0..4) { $b = New-Object Drawing.SolidBrush ([Drawing.Color]::FromArgb(55, 0, 0, 0)); $g.FillPath($b, (New-Oval ($x + 4) ($foot + 5) ($rx + 5 - 2 * $i) ($ry + 5 - 2 * $i))); $b.Dispose() }
  $body = New-Object Drawing.Drawing2D.GraphicsPath
  $body.AddArc($x - $rx, $y - $ry, 2 * $rx, 2 * $ry, 180, 180); $body.AddArc($x - $rx, $foot - $ry, 2 * $rx, 2 * $ry, 0, 180); $body.CloseFigure()
  $pen = New-Object Drawing.Pen $edge, 7; $pen.LineJoin = $round; $g.DrawPath($pen, $body); $pen.Dispose()
  $b = New-Object Drawing.Drawing2D.LinearGradientBrush (New-Object Drawing.PointF ($x - $rx - 1), 0), (New-Object Drawing.PointF ($x + $rx + 1), 0), (Get-Rgb 255 $low), (Get-Rgb 255 $low)
  $mix = New-Object Drawing.Drawing2D.ColorBlend 3; $mix.Colors = (Get-Rgb 255 $low), (Get-Rgb 255 $side), (Get-Rgb 255 $low); $mix.Positions = 0, 0.35, 1; $b.InterpolationColors = $mix
  $g.FillPath($b, $body); $b.Dispose()
  $b = New-Object Drawing.SolidBrush (Get-Rgb 255 $top); $g.FillPath($b, (New-Oval $x $y $rx $ry)); $b.Dispose()
  $pen = New-Object Drawing.Pen (Get-Rgb 255 $low), 2; $g.DrawPath($pen, (New-Oval $x $y ($rx - 1) ($ry - 1))); $pen.Dispose()
}
function Add-Diamond($g, $on) {  # from the back to the front. The lit one is lower the further back it is: nothing hides its side there, and it looked too tall
  foreach ($i in 0, 3, 1, 2) {
    if ($i -eq $on) { $high = (12, 15, 19, 15)[$i]; Add-Button $g $at[$i][0] ($at[$i][1] + 16 - $high) 22 $high 95 190 255 } else { Add-Button $g $at[$i][0] ($at[$i][1] + 3) 16.5 13 38 88 142 }
  }
}
function Add-Arrow($g, $to, $fill) {  # on an arm of the cross, pointing outwards: a plus became a D-pad
  $a = New-Poly @(@(64, 13), @(78, 32), @(50, 32)); $m = New-Object Drawing.Drawing2D.Matrix; $m.RotateAt(90 * $to, (New-Object Drawing.PointF 64, 64)); $a.Transform($m)
  $b = New-Object Drawing.SolidBrush $fill; $g.FillPath($b, $a); $b.Dispose()
}
function Add-Cross($g, [int]$on) {
  $c = 20; $e = 58  # half the width of an arm, its reach
  $a = 64 - $c; $z = 64 + $c; $n = 64 - $e; $f = 64 + $e
  Add-Shape $g (New-Poly @(@($a, $n), @($z, $n), @($z, $a), @($f, $a), @($f, $z), @($z, $z), @($z, $f), @($a, $f), @($a, $z), @($n, $z), @($n, $a), @($a, $a))) $dark
  foreach ($i in 0..3) { if ($i -ne $on) { Add-Arrow $g $i $(if ($on -lt 0) { $lit } else { Get-Rgb 255 175 }) } }
  if ($on -lt 0) { $b = New-Object Drawing.SolidBrush (Get-Rgb 255 55); $g.FillPath($b, (New-Dot 64 64 12)); $b.Dispose(); return }  # the hollow in the middle
  $t = 64 - 10
  $arm = New-Poly @(@($a, $n), @($z, $n), @($z, ($a - 4)), @(64, $t), @($a, ($a - 4)))
  $m = New-Object Drawing.Drawing2D.Matrix; $m.RotateAt(90 * $on, (New-Object Drawing.PointF 64, 64)); $arm.Transform($m)
  Add-Shape $g $arm $lit 5; Add-Arrow $g $on (Get-Rgb 255 20)
}
function Add-Stick($g, $s) {  # moved: from above, with an arrow to each side
  foreach ($i in 0..3) {
    $a = New-Poly @(@(64, 3), @(82, 22), @(46, 22)); $m = New-Object Drawing.Drawing2D.Matrix; $m.RotateAt(90 * $i, (New-Object Drawing.PointF 64, 64)); $a.Transform($m)
    Add-Shape $g $a $lit 6
  }
  Add-Shape $g (New-Dot 64 64 34) $lit; Add-Text $g $s 64 64 38 (Get-Rgb 255 20)
}
function Add-Push($g, $s) {  # pushed in: from the side, with an arrow down onto it, and its letter beside it
  $p = New-Object Drawing.Drawing2D.GraphicsPath
  $p.AddString($s, (New-Object Drawing.FontFamily 'Arial'), 1, 100, (New-Object Drawing.PointF 0, 0), [Drawing.StringFormat]::GenericTypographic)
  $b = $p.GetBounds(); $k = 64 / $b.Height
  $p.Transform((New-Object Drawing.Drawing2D.Matrix $k, 0, 0, $k, (6 - $b.X * $k), (64 - ($b.Y + $b.Height / 2) * $k)))
  Add-Shape $g $p $lit 8
  Add-Shape $g (New-Round 72 104 90 18 9) $dark                                                    # the pad
  Add-Shape $g (New-Poly @(@(106, 80), @(128, 80), @(134, 104), @(100, 104))) $mid                 # the stem
  Add-Shape $g (New-Round 80 62 74 20 10) $lit                                                     # the cap
  Add-Shape $g (New-Poly @(@(108, 6), @(126, 6), @(126, 26), @(142, 26), @(117, 52), @(92, 26), @(108, 26))) $lit
}
foreach ($pad in 'xbox', 'ps3') {
  $face = if ($pad -eq 'xbox') { 'Y', 'B', 'A', 'X' } else { 'triangle', 'circle', 'cross', 'square' }
  for ($i = 0; $i -lt 4; $i++) {
    Save-Picture "$pad\$($face[$i]).png" 128 124 { param($g) Add-Diamond $g $i }
    Save-Picture "$pad\dpad_$(('up', 'right', 'down', 'left')[$i]).png" 128 128 { param($g) Add-Cross $g $i }
  }
  Save-Picture "$pad\hud_dpad.png" 128 128 { param($g) Add-Cross $g -1 }
  $sticks = if ($pad -eq 'xbox') { 'LS', 'RS' } else { 'L3', 'R3' }
  foreach ($s in $sticks) { Save-Picture "$pad\$s.png" 168 128 { param($g) Add-Push $g $s.Substring(0, 1) } }
  foreach ($s in 'L', 'R') { Save-Picture "$pad\stick_$s.png" 128 128 { param($g) Add-Stick $g $s } }
}
# Shoulder buttons are flat, triggers tall. The Switch has other names for them, and + and -.
foreach ($s in @('xbox\LB', 'LB'), @('xbox\RB', 'RB'), @('ps3\L1', 'L1'), @('ps3\R1', 'R1'), @('xbox\switch_L', 'L'), @('xbox\switch_R', 'R')) {
  Save-Picture "$($s[0]).png" 128 84 { param($g) Add-Shape $g (New-Round 6 8 116 68 24) $lit; Add-Text $g $s[1] 64 42 40 (Get-Rgb 255 20) }
}
foreach ($s in @('xbox\LT', 'LT'), @('xbox\RT', 'RT'), @('ps3\L2', 'L2'), @('ps3\R2', 'R2'), @('xbox\switch_ZL', 'ZL'), @('xbox\switch_ZR', 'ZR')) {
  Save-Picture "$($s[0]).png" 112 128 { param($g)
    $p = New-Object Drawing.Drawing2D.GraphicsPath
    $p.AddArc(8, 8, 92, 92, 180, 90); $p.AddLine(54, 8, 90, 8); $p.AddArc(80, 8, 24, 24, 270, 90); $p.AddArc(76, 92, 28, 28, 0, 90); $p.AddArc(8, 92, 28, 28, 90, 90); $p.CloseFigure()
    if ($s[1] -match '^(R|ZR)') { $p.Transform((New-Object Drawing.Drawing2D.Matrix -1, 0, 0, 1, 112, 0)) }  # the round side is the outer one
    Add-Shape $g $p $lit; Add-Text $g $s[1] 56 70 46 (Get-Rgb 255 20) 74 }
}
foreach ($f in 'xbox\start', 'ps3\start') {
  Save-Picture "$f.png" 128 108 { param($g) Add-Shape $g (New-Round 8 8 112 92 40) $lit; foreach ($y in 34, 54, 74) { $g.FillRectangle((New-Object Drawing.SolidBrush (Get-Rgb 255 20)), 36, $y - 5, 56, 10) } }
}
foreach ($f in 'xbox\back', 'ps3\select') {
  Save-Picture "$f.png" 128 108 { param($g) Add-Shape $g (New-Round 8 8 112 92 40) $lit; $p = New-Object Drawing.Pen (Get-Rgb 255 20), 9; $g.DrawRectangle($p, 38, 28, 34, 30); $g.FillRectangle((New-Object Drawing.SolidBrush (Get-Rgb 255 20)), 58, 46, 36, 34) }
}
foreach ($s in @('switch_plus', 1), @('switch_minus', 0)) {
  Save-Picture "xbox\$($s[0]).png" 128 108 { param($g) Add-Shape $g (New-Dot 64 54 46) $lit; $b = New-Object Drawing.SolidBrush (Get-Rgb 255 20); $g.FillRectangle($b, 36, 47, 56, 14); if ($s[1]) { $g.FillRectangle($b, 57, 26, 14, 56) } }
}
# All of them together, large and as small as in the game, on a dark, a middle and a bright ground
$rows = @('A', 'B', 'X', 'Y', 'dpad_up', 'dpad_down', 'dpad_left', 'dpad_right', 'stick_L', 'LS', 'RS', 'LB', 'RB', 'LT', 'RT', 'start', 'back'),
        @('cross', 'circle', 'square', 'triangle', 'dpad_up', 'dpad_down', 'dpad_left', 'dpad_right', 'stick_L', 'L3', 'R3', 'L1', 'R1', 'L2', 'R2', 'start', 'select'),
        @('A', 'B', 'X', 'Y', 'dpad_up', 'dpad_down', 'dpad_left', 'dpad_right', 'hud_dpad', 'LS', 'RS', 'switch_L', 'switch_R', 'switch_ZL', 'switch_ZR', 'switch_plus', 'switch_minus')
$sheet = New-Object Drawing.Bitmap 1360, 690; $g = [Drawing.Graphics]::FromImage($sheet); $g.InterpolationMode = 'HighQualityBicubic'; $g.TextRenderingHint = 'AntiAlias'
$font = New-Object Drawing.Font 'Arial', 11; $grounds = 38, 110, 205
$g.Clear((Get-Rgb 255 38))
for ($r = 0; $r -lt 3; $r++) {
  $y = 10 + $r * 230; $folder = ('xbox', 'ps3', 'xbox')[$r]
  $g.DrawString(('Xbox', 'PlayStation', 'Switch')[$r], $font, [Drawing.Brushes]::White, 8, $y)
  for ($k = 0; $k -lt 3; $k++) { $g.FillRectangle((New-Object Drawing.SolidBrush (Get-Rgb 255 $grounds[$k])), 0, $y + 105 + $k * 38, 1360, 38) }
  for ($i = 0; $i -lt 17; $i++) {
    $p = New-Object Drawing.Bitmap (Join-Path $to "$folder\$($rows[$r][$i]).png"); $x = 10 + $i * 79; $by = [Math]::Max(2, $p.Width / 72)
    $g.DrawImage($p, [int]$x, [int]($y + 26), [int]($p.Width / $by), [int]($p.Height / $by))
    for ($k = 0; $k -lt 3; $k++) { $g.DrawImage($p, [int]($x + 18), [int]($y + 110 + $k * 38), [int]($p.Width / 4.6), [int]($p.Height / 4.6)) }
    $p.Dispose()
  }
}
$g.Dispose(); $sheet.Save((Join-Path $to 'overview.png'), [Drawing.Imaging.ImageFormat]::Png); $sheet.Dispose()
"drawn in $to"
