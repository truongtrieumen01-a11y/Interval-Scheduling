Add-Type -AssemblyName System.Drawing

$ErrorActionPreference = "Stop"
$figDir = Join-Path $PSScriptRoot "..\report\figures"
New-Item -ItemType Directory -Force $figDir | Out-Null
$dataDir = Join-Path $PSScriptRoot "..\data"

function New-Color([string]$hex) {
    return [System.Drawing.ColorTranslator]::FromHtml($hex)
}

function Median([double[]]$arr) {
    $s = $arr | Sort-Object
    $n = $s.Count
    if ($n -eq 0) { return 0.0 }
    if ($n % 2 -eq 1) { return $s[[int](($n - 1) / 2)] }
    return 0.5 * ($s[$n / 2 - 1] + $s[$n / 2])
}

function Draw-Marker($g, [string]$kind, [float]$x, [float]$y, $brush, $whitePen) {
    $r = 4.2
    if ($kind -eq "circle") {
        $g.FillEllipse($brush, $x - $r, $y - $r, 2 * $r, 2 * $r)
        $g.DrawEllipse($whitePen, $x - $r, $y - $r, 2 * $r, 2 * $r)
    } elseif ($kind -eq "square") {
        $g.FillRectangle($brush, $x - $r, $y - $r, 2 * $r, 2 * $r)
        $g.DrawRectangle($whitePen, $x - $r, $y - $r, 2 * $r, 2 * $r)
    } elseif ($kind -eq "diamond") {
        $d = $r + 1.2
        $pts = @(
            [System.Drawing.PointF]::new($x, $y - $d),
            [System.Drawing.PointF]::new($x + $d, $y),
            [System.Drawing.PointF]::new($x, $y + $d),
            [System.Drawing.PointF]::new($x - $d, $y)
        )
        $g.FillPolygon($brush, $pts)
        $g.DrawPolygon($whitePen, $pts)
    }
}

function Render-ErlebachWisPng {
    $rows = Import-Csv (Join-Path $dataDir "erlebach_verify_wis.csv")
    $regimes = @(
        @{ Key = "uniform"; Label = "Uniform Times" },
        @{ Key = "clustered"; Label = "Clustered Times" },
        @{ Key = "long_tail"; Label = "Long-Tail Durations" }
    )
    $ns = @(50, 100, 200, 300, 400, 500)
    $series = @(
        @{ Key = "r0_max"; Label = "GREEDY_0 (No Preempt) Max"; Color = "#D95F02"; Kind = "circle"; Dash = $false },
        @{ Key = "r0_med"; Label = "GREEDY_0 (No Preempt) Median"; Color = "#E69F00"; Kind = "square"; Dash = $true },
        @{ Key = "rh_max"; Label = "GREEDY_0.5 (Preemptive) Max"; Color = "#1B9E77"; Kind = "diamond"; Dash = $false },
        @{ Key = "rh_med"; Label = "GREEDY_0.5 (Preemptive) Median"; Color = "#2B5C8F"; Kind = "circle"; Dash = $true }
    )

    $stats = @{}
    $rawMax = 4.2
    foreach ($reg in $regimes) {
        $list = @()
        foreach ($n in $ns) {
            $sub = $rows | Where-Object { $_.regime -eq $reg.Key -and [int]$_.n -eq $n }
            [double[]]$r0 = $sub | ForEach-Object { [double]$_.ratio_no_preempt }
            [double[]]$rh = $sub | ForEach-Object { [double]$_.ratio_alpha_0_5 }
            $r0m = ($r0 | Measure-Object -Maximum).Maximum
            $rhm = ($rh | Measure-Object -Maximum).Maximum
            if ($r0m -gt $rawMax) { $rawMax = $r0m }
            $list += @{ n = $n; r0_max = $r0m; r0_med = (Median $r0); rh_max = $rhm; rh_med = (Median $rh) }
        }
        $stats[$reg.Key] = $list
    }
    $yMax = [math]::Ceiling($rawMax)

    $W = 1480; $H = 540
    $bmp = New-Object System.Drawing.Bitmap $W, $H
    $g = [System.Drawing.Graphics]::FromImage($bmp)
    $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.TextRenderingHint = [System.Drawing.Text.TextRenderingHint]::ClearTypeGridFit
    $g.Clear([System.Drawing.Color]::White)

    $fTitle = New-Object System.Drawing.Font "Segoe UI", 16, ([System.Drawing.FontStyle]::Bold)
    $fSub = New-Object System.Drawing.Font "Segoe UI", 10.5
    $fPanel = New-Object System.Drawing.Font "Segoe UI", 11.5, ([System.Drawing.FontStyle]::Bold)
    $fAxis = New-Object System.Drawing.Font "Segoe UI", 9.5
    $fLabel = New-Object System.Drawing.Font "Segoe UI", 10.5
    $fBoldSmall = New-Object System.Drawing.Font "Segoe UI", 9.5, ([System.Drawing.FontStyle]::Bold)

    $sfCenter = New-Object System.Drawing.StringFormat; $sfCenter.Alignment = [System.Drawing.StringAlignment]::Center
    $sfRight = New-Object System.Drawing.StringFormat; $sfRight.Alignment = [System.Drawing.StringAlignment]::Far

    $bTitle = New-Object System.Drawing.SolidBrush (New-Color "#1F4E79")
    $bSub = New-Object System.Drawing.SolidBrush (New-Color "#555555")
    $bText = New-Object System.Drawing.SolidBrush (New-Color "#222222")
    $bPanelBg = New-Object System.Drawing.SolidBrush (New-Color "#FAFAFA")
    $bRed = New-Object System.Drawing.SolidBrush (New-Color "#B2182B")
    $pBorder = New-Object System.Drawing.Pen (New-Color "#CCCCCC"), 1.2
    $pGrid = New-Object System.Drawing.Pen (New-Color "#E6E6E6"), 1.0
    $pWhite = New-Object System.Drawing.Pen ([System.Drawing.Color]::White), 1.1
    $pBound = New-Object System.Drawing.Pen (New-Color "#B2182B"), 2.0
    $pBound.DashPattern = @(5, 3)

    $g.DrawString("Erlebach & Spieksma (2003) WIS Verification: OPT / ALG Ratio vs n", $fTitle, $bTitle, ($W / 2), 14, $sfCenter)
    $g.DrawString("540 trials (30 per regime x n) | Theoretical bound for GREEDY_0.5 on WIS: OPT / ALG <= 4.0 (0 violations)", $fSub, $bSub, ($W / 2), 44, $sfCenter)

    $top = 88; $bot = 82; $left = 74; $right = 30; $gap = 52
    $pw = ($W - $left - $right - 2 * $gap) / 3.0
    $ph = $H - $top - $bot

    for ($i = 0; $i -lt $regimes.Count; $i++) {
        $reg = $regimes[$i]
        $px = $left + $i * ($pw + $gap)
        $py = $top
        $g.FillRectangle($bPanelBg, [float]$px, [float]$py, [float]$pw, [float]$ph)
        $g.DrawRectangle($pBorder, [float]$px, [float]$py, [float]$pw, [float]$ph)
        $g.DrawString($reg.Label, $fPanel, $bText, ($px + $pw / 2), ($py - 24), $sfCenter)

        for ($yv = 0; $yv -le $yMax; $yv++) {
            $yy = $py + $ph - ($yv / $yMax) * $ph
            $g.DrawLine($pGrid, [float]$px, [float]$yy, [float]($px + $pw), [float]$yy)
            if ($i -eq 0) {
                $g.DrawString("$yv.0", $fAxis, $bText, [float]($px - 8), [float]($yy - 8), $sfRight)
            }
        }

        $yb = $py + $ph - (4.0 / $yMax) * $ph
        $g.DrawLine($pBound, [float]$px, [float]$yb, [float]($px + $pw), [float]$yb)
        $g.DrawString("Bound = 4.0", $fBoldSmall, $bRed, [float]($px + $pw - 6), [float]($yb - 18), $sfRight)

        foreach ($nv in $ns) {
            $xx = $px + (($nv - 50.0) / 450.0) * $pw
            $g.DrawLine($pGrid, [float]$xx, [float]$py, [float]$xx, [float]($py + $ph))
            $g.DrawString("$nv", $fAxis, $bText, [float]$xx, [float]($py + $ph + 8), $sfCenter)
        }
        $g.DrawString("n (intervals)", $fLabel, $bText, ($px + $pw / 2), ($py + $ph + 28), $sfCenter)

        $list = $stats[$reg.Key]
        foreach ($s in $series) {
            $col = New-Color $s.Color
            $pen = New-Object System.Drawing.Pen $col, 2.4
            if ($s.Dash) { $pen.DashPattern = @(4, 3) }
            $br = New-Object System.Drawing.SolidBrush $col
            $pts = New-Object System.Collections.Generic.List[System.Drawing.PointF]
            foreach ($d in $list) {
                $xx = $px + (($d.n - 50.0) / 450.0) * $pw
                $yy = $py + $ph - ($d[$s.Key] / $yMax) * $ph
                $pts.Add([System.Drawing.PointF]::new([float]$xx, [float]$yy))
            }
            $g.DrawLines($pen, $pts.ToArray())
            foreach ($pt in $pts) { Draw-Marker $g $s.Kind $pt.X $pt.Y $br $pWhite }
            $pen.Dispose(); $br.Dispose()
        }
    }

    $g.TranslateTransform(20, ($top + $ph / 2))
    $g.RotateTransform(-90)
    $g.DrawString("OPT / ALG Ratio", $fLabel, $bText, 0, 0, $sfCenter)
    $g.ResetTransform()

    $lx = 165; $ly = $H - 28
    foreach ($s in $series) {
        $col = New-Color $s.Color
        $pen = New-Object System.Drawing.Pen $col, 2.6
        if ($s.Dash) { $pen.DashPattern = @(4, 3) }
        $br = New-Object System.Drawing.SolidBrush $col
        $g.DrawLine($pen, [float]$lx, [float]($ly + 7), [float]($lx + 26), [float]($ly + 7))
        Draw-Marker $g $s.Kind ($lx + 13) ($ly + 7) $br $pWhite
        $g.DrawString($s.Label, $fAxis, $bText, [float]($lx + 32), [float]$ly)
        $lx += 295
        $pen.Dispose(); $br.Dispose()
    }

    $bmp.Save((Join-Path $figDir "erlebach_wis_ratios.png"), [System.Drawing.Imaging.ImageFormat]::Png)
    $g.Dispose(); $bmp.Dispose()
}

function Render-ErlebachWjispPng {
    $rows = Import-Csv (Join-Path $dataDir "erlebach_verify_wjisp.csv")
    $regimes = @(
        @{ Key = "uniform"; Label = "Uniform Times" },
        @{ Key = "clustered"; Label = "Clustered Times" },
        @{ Key = "long_tail"; Label = "Long-Tail Durations" }
    )
    $variants = @(
        @{ Key = "unit_jisp"; Title = "Unit-Weight JISP (GREEDY_0)"; Bound = 2.0; YMax = 2.3 },
        @{ Key = "arb_wjisp"; Title = "Arbitrary-Weight WJISP (GREEDY_0.5)"; Bound = 8.0; YMax = 9.0 }
    )

    $W = 1320; $H = 530
    $bmp = New-Object System.Drawing.Bitmap $W, $H
    $g = [System.Drawing.Graphics]::FromImage($bmp)
    $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.TextRenderingHint = [System.Drawing.Text.TextRenderingHint]::ClearTypeGridFit
    $g.Clear([System.Drawing.Color]::White)

    $fTitle = New-Object System.Drawing.Font "Segoe UI", 16, ([System.Drawing.FontStyle]::Bold)
    $fSub = New-Object System.Drawing.Font "Segoe UI", 10.5
    $fPanel = New-Object System.Drawing.Font "Segoe UI", 11.5, ([System.Drawing.FontStyle]::Bold)
    $fAxis = New-Object System.Drawing.Font "Segoe UI", 9.5
    $fVal = New-Object System.Drawing.Font "Segoe UI", 9.5, ([System.Drawing.FontStyle]::Bold)
    $fLabel = New-Object System.Drawing.Font "Segoe UI", 10.5

    $sfCenter = New-Object System.Drawing.StringFormat; $sfCenter.Alignment = [System.Drawing.StringAlignment]::Center
    $sfRight = New-Object System.Drawing.StringFormat; $sfRight.Alignment = [System.Drawing.StringAlignment]::Far

    $bTitle = New-Object System.Drawing.SolidBrush (New-Color "#1F4E79")
    $bSub = New-Object System.Drawing.SolidBrush (New-Color "#555555")
    $bText = New-Object System.Drawing.SolidBrush (New-Color "#222222")
    $bPanelBg = New-Object System.Drawing.SolidBrush (New-Color "#FAFAFA")
    $bMed = New-Object System.Drawing.SolidBrush (New-Color "#1B9E77")
    $bMax = New-Object System.Drawing.SolidBrush (New-Color "#D95F02")
    $bRed = New-Object System.Drawing.SolidBrush (New-Color "#B2182B")
    $pBorder = New-Object System.Drawing.Pen (New-Color "#CCCCCC"), 1.2
    $pGrid = New-Object System.Drawing.Pen (New-Color "#E6E6E6"), 1.0
    $pBound = New-Object System.Drawing.Pen (New-Color "#B2182B"), 2.2
    $pBound.DashPattern = @(5, 3)

    $g.DrawString("Erlebach & Spieksma (2003) WJISP Exact Verification (600 Trials)", $fTitle, $bTitle, ($W / 2), 14, $sfCenter)
    $g.DrawString("num_jobs = 8, k = 2..3 intervals/job | Exact branch-and-bound OPT vs GREEDY_alpha (0 violations)", $fSub, $bSub, ($W / 2), 44, $sfCenter)

    $top = 88; $bot = 82; $left = 74; $right = 34; $gap = 72
    $pw = ($W - $left - $right - $gap) / 2.0
    $ph = $H - $top - $bot

    for ($vi = 0; $vi -lt $variants.Count; $vi++) {
        $v = $variants[$vi]
        $px = $left + $vi * ($pw + $gap)
        $py = $top
        $yMax = $v.YMax

        $g.FillRectangle($bPanelBg, [float]$px, [float]$py, [float]$pw, [float]$ph)
        $g.DrawRectangle($pBorder, [float]$px, [float]$py, [float]$pw, [float]$ph)
        $g.DrawString($v.Title, $fPanel, $bText, ($px + $pw / 2), ($py - 24), $sfCenter)

        for ($ti = 0; $ti -le 5; $ti++) {
            $yv = $yMax * $ti / 5.0
            $yy = $py + $ph - ($yv / $yMax) * $ph
            $g.DrawLine($pGrid, [float]$px, [float]$yy, [float]($px + $pw), [float]$yy)
            $g.DrawString(("{0:F1}" -f $yv), $fAxis, $bText, [float]($px - 8), [float]($yy - 8), $sfRight)
        }

        $yb = $py + $ph - ($v.Bound / $yMax) * $ph
        $g.DrawLine($pBound, [float]$px, [float]$yb, [float]($px + $pw), [float]$yb)
        $g.DrawString(("Theoretical Bound = {0:F1}" -f $v.Bound), $fVal, $bRed, [float]($px + $pw - 8), [float]($yb - 18), $sfRight)

        $slotW = $pw / 3.0
        $barW = 48.0
        for ($ri = 0; $ri -lt $regimes.Count; $ri++) {
            $r = $regimes[$ri]
            [double[]]$vals = $rows | Where-Object { $_.variant -eq $v.Key -and $_.regime -eq $r.Key } | ForEach-Object { [double]$_.ratio }
            $medV = Median $vals
            $maxV = ($vals | Measure-Object -Maximum).Maximum
            $cx = $px + ($ri + 0.5) * $slotW

            $bx1 = $cx - $barW * 1.08
            $by1 = $py + $ph - ($medV / $yMax) * $ph
            $g.FillRectangle($bMed, [float]$bx1, [float]$by1, [float]$barW, [float]($py + $ph - $by1))
            $g.DrawString(("{0:F3}" -f $medV), $fVal, $bText, [float]($bx1 + $barW / 2), [float]($by1 - 18), $sfCenter)

            $bx2 = $cx + $barW * 0.08
            $by2 = $py + $ph - ($maxV / $yMax) * $ph
            $g.FillRectangle($bMax, [float]$bx2, [float]$by2, [float]$barW, [float]($py + $ph - $by2))
            $g.DrawString(("{0:F3}" -f $maxV), $fVal, $bText, [float]($bx2 + $barW / 2), [float]($by2 - 18), $sfCenter)

            $g.DrawString($r.Label, $fAxis, $bText, [float]$cx, [float]($py + $ph + 10), $sfCenter)
        }

        $g.TranslateTransform(($px - 44), ($py + $ph / 2))
        $g.RotateTransform(-90)
        $g.DrawString("OPT / ALG Ratio", $fLabel, $bText, 0, 0, $sfCenter)
        $g.ResetTransform()
    }

    $lx = 340; $ly = $H - 28
    $g.FillRectangle($bMed, [float]$lx, [float]($ly + 2), 18, 12)
    $g.DrawString("Empirical Median (100 trials/regime)", $fAxis, $bText, [float]($lx + 24), [float]$ly)
    $lx += 275
    $g.FillRectangle($bMax, [float]$lx, [float]($ly + 2), 18, 12)
    $g.DrawString("Empirical Max (100 trials/regime)", $fAxis, $bText, [float]($lx + 24), [float]$ly)
    $lx += 265
    $g.DrawLine($pBound, [float]$lx, [float]($ly + 8), [float]($lx + 22), [float]($ly + 8))
    $g.DrawString("Theoretical Upper Bound", $fAxis, $bText, [float]($lx + 28), [float]$ly)

    $bmp.Save((Join-Path $figDir "erlebach_wjisp_bounds.png"), [System.Drawing.Imaging.ImageFormat]::Png)
    $g.Dispose(); $bmp.Dispose()
}

function Render-FosdemPng {
    $rows = Import-Csv (Join-Path $dataDir "app_results.csv")
    $map = @{}
    foreach ($r in $rows) {
        $map["$($r.scenario)|$($r.algorithm)"] = @{
            count = [int]$r.selected_count
            weight = [int]$r.total_weight
            gap = [double]$r.gap_vs_opt
        }
    }

    $algos = @(
        @{ Key = "Greedy_EFT"; Label = "Greedy EFT"; Color = "#D95F02" },
        @{ Key = "Greedy_MaxWeight"; Label = "Max-Weight"; Color = "#7570B3" },
        @{ Key = "Greedy_MaxDensity"; Label = "Max-Density"; Color = "#66A61E" },
        @{ Key = "GREEDY_alpha_0.5"; Label = "GREEDY_0.5"; Color = "#1B9E77" },
        @{ Key = "Weighted_DP_OPT"; Label = "DP (OPT)"; Color = "#1F4E79" }
    )
    $scenarios = @(
        @{ Key = "weight_duration_min"; Title = "Duration-Weighted (minutes)"; CMax = 60.0; WMax = 620.0 },
        @{ Key = "weight_num_speakers"; Title = "Speaker-Weighted (speakers)"; CMax = 60.0; WMax = 110.0 }
    )

    $W = 1360; $H = 760
    $bmp = New-Object System.Drawing.Bitmap $W, $H
    $g = [System.Drawing.Graphics]::FromImage($bmp)
    $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.TextRenderingHint = [System.Drawing.Text.TextRenderingHint]::ClearTypeGridFit
    $g.Clear([System.Drawing.Color]::White)

    $fTitle = New-Object System.Drawing.Font "Segoe UI", 16, ([System.Drawing.FontStyle]::Bold)
    $fSub = New-Object System.Drawing.Font "Segoe UI", 10.5
    $fPanel = New-Object System.Drawing.Font "Segoe UI", 11.5, ([System.Drawing.FontStyle]::Bold)
    $fAxis = New-Object System.Drawing.Font "Segoe UI", 9.5
    $fVal = New-Object System.Drawing.Font "Segoe UI", 9.0, ([System.Drawing.FontStyle]::Bold)
    $fLabel = New-Object System.Drawing.Font "Segoe UI", 10.5

    $sfCenter = New-Object System.Drawing.StringFormat; $sfCenter.Alignment = [System.Drawing.StringAlignment]::Center
    $sfRight = New-Object System.Drawing.StringFormat; $sfRight.Alignment = [System.Drawing.StringAlignment]::Far

    $bTitle = New-Object System.Drawing.SolidBrush (New-Color "#1F4E79")
    $bSub = New-Object System.Drawing.SolidBrush (New-Color "#555555")
    $bText = New-Object System.Drawing.SolidBrush (New-Color "#222222")
    $bPanelBg = New-Object System.Drawing.SolidBrush (New-Color "#FAFAFA")
    $pBorder = New-Object System.Drawing.Pen (New-Color "#CCCCCC"), 1.2
    $pGrid = New-Object System.Drawing.Pen (New-Color "#E6E6E6"), 1.0

    $g.DrawString("FOSDEM 2026 Real Schedule (n = 553): Selected Count vs Total Weight", $fTitle, $bTitle, ($W / 2), 14, $sfCenter)
    $g.DrawString("Unweighted baseline: all 5 algorithms select 52 events | Weighted scenarios expose count-vs-value tradeoff", $fSub, $bSub, ($W / 2), 44, $sfCenter)

    $top = 88; $bot = 74; $left = 78; $right = 34; $colGap = 72; $rowGap = 76
    $pw = ($W - $left - $right - $colGap) / 2.0
    $ph = ($H - $top - $bot - $rowGap) / 2.0

    for ($ri = 0; $ri -lt $scenarios.Count; $ri++) {
        $sc = $scenarios[$ri]
        $py = $top + $ri * ($ph + $rowGap)
        $panels = @(
            @{ Col = 0; Metric = "count"; Title = "$($sc.Title) | Selected Event Count"; YLabel = "Selected Events"; YMax = $sc.CMax },
            @{ Col = 1; Metric = "weight"; Title = "$($sc.Title) | Total Weight Achieved"; YLabel = "Total Weight"; YMax = $sc.WMax }
        )
        foreach ($p in $panels) {
            $px = $left + $p.Col * ($pw + $colGap)
            $yMax = $p.YMax

            $g.FillRectangle($bPanelBg, [float]$px, [float]$py, [float]$pw, [float]$ph)
            $g.DrawRectangle($pBorder, [float]$px, [float]$py, [float]$pw, [float]$ph)
            $g.DrawString($p.Title, $fPanel, $bText, ($px + $pw / 2), ($py - 24), $sfCenter)

            for ($ti = 0; $ti -le 5; $ti++) {
                $yv = $yMax * $ti / 5.0
                $yy = $py + $ph - ($yv / $yMax) * $ph
                $g.DrawLine($pGrid, [float]$px, [float]$yy, [float]($px + $pw), [float]$yy)
                $g.DrawString("$([int][math]::Round($yv))", $fAxis, $bText, [float]($px - 8), [float]($yy - 8), $sfRight)
            }

            $slotW = $pw / $algos.Count
            $barW = $slotW * 0.56
            for ($ai = 0; $ai -lt $algos.Count; $ai++) {
                $a = $algos[$ai]
                $entry = $map["$($sc.Key)|$($a.Key)"]
                $val = $entry[$p.Metric]
                $cx = $px + ($ai + 0.5) * $slotW
                $bx = $cx - $barW / 2.0
                $by = $py + $ph - ($val / $yMax) * $ph
                $br = New-Object System.Drawing.SolidBrush (New-Color $a.Color)
                $g.FillRectangle($br, [float]$bx, [float]$by, [float]$barW, [float]($py + $ph - $by))
                $br.Dispose()

                $lbl = "$val"
                if ($p.Metric -eq "weight" -and $a.Key -ne "Weighted_DP_OPT") {
                    $lbl = ("{0} ({1:F1}%)" -f $val, ($entry.gap * 100.0))
                }
                $g.DrawString($lbl, $fVal, $bText, [float]$cx, [float]($by - 17), $sfCenter)
                $g.DrawString($a.Label, $fAxis, $bText, [float]$cx, [float]($py + $ph + 8), $sfCenter)
            }

            $g.TranslateTransform(($px - 54), ($py + $ph / 2))
            $g.RotateTransform(-90)
            $g.DrawString($p.YLabel, $fLabel, $bText, 0, 0, $sfCenter)
            $g.ResetTransform()
        }
    }

    $g.DrawString("Percentage in parentheses on Total Weight bars denotes optimality gap: optimal / greedy - 1.", $fAxis, $bSub, ($W / 2), ($H - 26), $sfCenter)

    $bmp.Save((Join-Path $figDir "fosdem_count_vs_weight.png"), [System.Drawing.Imaging.ImageFormat]::Png)
    $g.Dispose(); $bmp.Dispose()
}

Render-ErlebachWisPng
Render-ErlebachWjispPng
Render-FosdemPng
Write-Host "Rendered PNG charts in report/figures/: erlebach_wis_ratios.png, erlebach_wjisp_bounds.png, fosdem_count_vs_weight.png"
