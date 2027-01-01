Add-Type -AssemblyName System.Drawing

$ErrorActionPreference = "Stop"
$figDir = Join-Path $PSScriptRoot "..\report\figures"
New-Item -ItemType Directory -Force $figDir | Out-Null
$dataDir = Join-Path $PSScriptRoot "..\data"

function New-Color([string]$hex) {
    return [System.Drawing.ColorTranslator]::FromHtml($hex)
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

function Render-GapPanels([string]$metric, [string]$title, [string]$yLabel, [string]$outFile) {
    $rows = Import-Csv (Join-Path $dataDir "gap_study_summary.csv")
    $regimes = @(
        @{ Key = "uniform";   Label = "Uniform Times" },
        @{ Key = "clustered"; Label = "Clustered Times (3 Peaks)" },
        @{ Key = "long_tail"; Label = "Long-Tail Durations (Pareto)" }
    )
    $series = @(
        @{ Key = "eft";  Label = "Weighted EFT Greedy";   Color = "#D95F02"; Kind = "circle";  Dashed = $false },
        @{ Key = "maxw"; Label = "Weighted Max-Weight";   Color = "#7570B3"; Kind = "square";  Dashed = $false },
        @{ Key = "dens"; Label = "Weighted Max-Density";  Color = "#1B9E77"; Kind = "diamond"; Dashed = $false },
        @{ Key = "unw";  Label = "Unweighted EFT (= 0)";  Color = "#222222"; Kind = "none";    Dashed = $true }
    )

    $rawMax = 0.0
    foreach ($r in $rows) {
        foreach ($s in $series) {
            $col = "$($s.Key)_$($metric)_gap"
            $v = [double]$r.$col
            if ($v -gt $rawMax) { $rawMax = $v }
        }
    }
    $step = if ($rawMax -le 0.45) { 0.05 } elseif ($rawMax -le 0.9) { 0.1 } else { 0.2 }
    $yMax = [Math]::Ceiling(($rawMax * 1.08) / $step) * $step

    $W = 1440; $H = 540
    $bmp = New-Object System.Drawing.Bitmap($W, $H)
    $g = [System.Drawing.Graphics]::FromImage($bmp)
    $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.TextRenderingHint = [System.Drawing.Text.TextRenderingHint]::ClearTypeGridFit
    $g.Clear([System.Drawing.Color]::White)

    $titleFont  = New-Object System.Drawing.Font("Segoe UI", 16, [System.Drawing.FontStyle]::Bold)
    $subFont    = New-Object System.Drawing.Font("Segoe UI", 10)
    $panelFont  = New-Object System.Drawing.Font("Segoe UI", 11.5, [System.Drawing.FontStyle]::Bold)
    $axisFont   = New-Object System.Drawing.Font("Segoe UI", 9.5)
    $labelFont  = New-Object System.Drawing.Font("Segoe UI", 10.5)
    $legendFont = New-Object System.Drawing.Font("Segoe UI", 10)

    $titleBrush = New-Object System.Drawing.SolidBrush((New-Color "#1F4E79"))
    $subBrush   = New-Object System.Drawing.SolidBrush((New-Color "#555555"))
    $textBrush  = New-Object System.Drawing.SolidBrush((New-Color "#222222"))
    $bgBrush    = New-Object System.Drawing.SolidBrush((New-Color "#FAFAFA"))
    $borderPen  = New-Object System.Drawing.Pen((New-Color "#CCCCCC"), 1)
    $gridPen    = New-Object System.Drawing.Pen((New-Color "#E2E2E2"), 1)
    $vGridPen   = New-Object System.Drawing.Pen((New-Color "#ECECEC"), 1)
    $whitePen   = New-Object System.Drawing.Pen([System.Drawing.Color]::White, 1)

    $sfCenter = New-Object System.Drawing.StringFormat
    $sfCenter.Alignment = [System.Drawing.StringAlignment]::Center
    $sfRight = New-Object System.Drawing.StringFormat
    $sfRight.Alignment = [System.Drawing.StringAlignment]::Far
    $sfRight.LineAlignment = [System.Drawing.StringAlignment]::Center

    $g.DrawString($title, $titleFont, $titleBrush, ($W / 2), 16, $sfCenter)
    $g.DrawString("Metric: optimal / greedy - 1  |  100 random trials per (regime, n)  |  base_seed = 20261219", $subFont, $subBrush, ($W / 2), 45, $sfCenter)

    $topPad = 92; $botPad = 82; $leftPad = 78; $rightPad = 34; $gap = 52
    $panelW = ($W - $leftPad - $rightPad - 2 * $gap) / 3.0
    $panelH = $H - $topPad - $botPad

    for ($idx = 0; $idx -lt $regimes.Count; $idx++) {
        $reg = $regimes[$idx]
        $px = $leftPad + $idx * ($panelW + $gap)
        $py = $topPad
        $g.FillRectangle($bgBrush, [float]$px, [float]$py, [float]$panelW, [float]$panelH)
        $g.DrawRectangle($borderPen, [float]$px, [float]$py, [float]$panelW, [float]$panelH)
        $g.DrawString($reg.Label, $panelFont, $textBrush, [float]($px + $panelW / 2), [float]($py - 24), $sfCenter)

        for ($ti = 0; $ti -le 5; $ti++) {
            $yv = $yMax * $ti / 5.0
            $yy = $py + $panelH - ($yv / $yMax) * $panelH
            $g.DrawLine($gridPen, [float]$px, [float]$yy, [float]($px + $panelW), [float]$yy)
            $g.DrawString(("{0:F2}" -f $yv), $axisFont, $subBrush, [float]($px - 6), [float]$yy, $sfRight)
        }
        foreach ($nv in @(50, 100, 200, 300, 400, 500)) {
            $xx = $px + (($nv - 50) / 450.0) * $panelW
            $g.DrawLine($vGridPen, [float]$xx, [float]$py, [float]$xx, [float]($py + $panelH))
            $g.DrawString("$nv", $axisFont, $subBrush, [float]$xx, [float]($py + $panelH + 6), $sfCenter)
        }
        $g.DrawString("n (number of intervals)", $labelFont, $textBrush, [float]($px + $panelW / 2), [float]($py + $panelH + 26), $sfCenter)

        $subRows = @($rows | Where-Object { $_.regime -eq $reg.Key } | Sort-Object { [int]$_.n })
        foreach ($s in $series) {
            $col = "$($s.Key)_$($metric)_gap"
            $c = New-Color $s.Color
            $pen = New-Object System.Drawing.Pen($c, 2.4)
            if ($s.Dashed) { $pen.DashStyle = [System.Drawing.Drawing2D.DashStyle]::Dash }
            $brush = New-Object System.Drawing.SolidBrush($c)

            $pts = @()
            foreach ($r in $subRows) {
                $xx = [float]($px + (([double]$r.n - 50.0) / 450.0) * $panelW)
                $yy = [float]($py + $panelH - ([double]$r.$col / $yMax) * $panelH)
                $pts += [System.Drawing.PointF]::new($xx, $yy)
            }
            if ($pts.Count -ge 2) {
                $g.DrawLines($pen, [System.Drawing.PointF[]]$pts)
            }
            if ($s.Kind -ne "none") {
                foreach ($pt in $pts) { Draw-Marker $g $s.Kind $pt.X $pt.Y $brush $whitePen }
            }
            $pen.Dispose(); $brush.Dispose()
        }
    }

    # Rotated Y-axis label
    $state = $g.Save()
    $g.TranslateTransform(22, [float]($topPad + $panelH / 2))
    $g.RotateTransform(-90)
    $g.DrawString($yLabel, $labelFont, $textBrush, 0, 0, $sfCenter)
    $g.Restore($state)

    # Bottom Legend
    $lx = ($W / 2) - 390
    $ly = $H - 26
    for ($i = 0; $i -lt $series.Count; $i++) {
        $s = $series[$i]
        $ox = [float]($lx + $i * 205)
        $c = New-Color $s.Color
        $pen = New-Object System.Drawing.Pen($c, 2.6)
        if ($s.Dashed) { $pen.DashStyle = [System.Drawing.Drawing2D.DashStyle]::Dash }
        $brush = New-Object System.Drawing.SolidBrush($c)
        $g.DrawLine($pen, $ox, [float]($ly + 8), [float]($ox + 28), [float]($ly + 8))
        if ($s.Kind -ne "none") { Draw-Marker $g $s.Kind ($ox + 14) ($ly + 8) $brush $whitePen }
        $g.DrawString($s.Label, $legendFont, $textBrush, [float]($ox + 35), [float]$ly)
        $pen.Dispose(); $brush.Dispose()
    }

    $bmp.Save((Join-Path $figDir $outFile), [System.Drawing.Imaging.ImageFormat]::Png)
    $g.Dispose(); $bmp.Dispose()
    Write-Host "Saved PNG: $outFile"
}

function Render-ScalingPng([string]$outFile) {
    $rows = Import-Csv (Join-Path $dataDir "complexity_scaling.csv")
    $panels = @(
        @{ Key = "uniform";      Label = "Uniform Instances (avg 5 runs)" },
        @{ Key = "nested_worst"; Label = "Nested Worst-Case (every pair overlaps)" }
    )
    $series = @(
        @{ Key = "dp_n2_ms";    Label = "DP O(n^2)";       Color = "#C0392B"; Kind = "square" },
        @{ Key = "dp_nlogn_ms"; Label = "DP O(n log n)";   Color = "#1F77B4"; Kind = "circle" },
        @{ Key = "greedy_ms";   Label = "Greedy O(n log n)"; Color = "#2CA02C"; Kind = "diamond" }
    )

    $W = 1140; $H = 490
    $bmp = New-Object System.Drawing.Bitmap($W, $H)
    $g = [System.Drawing.Graphics]::FromImage($bmp)
    $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.TextRenderingHint = [System.Drawing.Text.TextRenderingHint]::ClearTypeGridFit
    $g.Clear([System.Drawing.Color]::White)

    $titleFont  = New-Object System.Drawing.Font("Segoe UI", 16, [System.Drawing.FontStyle]::Bold)
    $subFont    = New-Object System.Drawing.Font("Segoe UI", 10)
    $panelFont  = New-Object System.Drawing.Font("Segoe UI", 11.5, [System.Drawing.FontStyle]::Bold)
    $axisFont   = New-Object System.Drawing.Font("Segoe UI", 9.5)
    $labelFont  = New-Object System.Drawing.Font("Segoe UI", 10.5)
    $legendFont = New-Object System.Drawing.Font("Segoe UI", 10)

    $titleBrush = New-Object System.Drawing.SolidBrush((New-Color "#1F4E79"))
    $subBrush   = New-Object System.Drawing.SolidBrush((New-Color "#555555"))
    $textBrush  = New-Object System.Drawing.SolidBrush((New-Color "#222222"))
    $bgBrush    = New-Object System.Drawing.SolidBrush((New-Color "#FAFAFA"))
    $borderPen  = New-Object System.Drawing.Pen((New-Color "#CCCCCC"), 1)
    $gridPen    = New-Object System.Drawing.Pen((New-Color "#E2E2E2"), 1)
    $vGridPen   = New-Object System.Drawing.Pen((New-Color "#ECECEC"), 1)
    $whitePen   = New-Object System.Drawing.Pen([System.Drawing.Color]::White, 1)

    $sfCenter = New-Object System.Drawing.StringFormat
    $sfCenter.Alignment = [System.Drawing.StringAlignment]::Center
    $sfRight = New-Object System.Drawing.StringFormat
    $sfRight.Alignment = [System.Drawing.StringAlignment]::Far
    $sfRight.LineAlignment = [System.Drawing.StringAlignment]::Center

    $g.DrawString("Empirical Runtime Scaling: O(n log n) vs O(n^2)", $titleFont, $titleBrush, ($W / 2), 16, $sfCenter)
    $g.DrawString("Compiled with g++ -std=c++17 -O2  |  n = 500 .. 20,000  |  base_seed = 20261219", $subFont, $subBrush, ($W / 2), 45, $sfCenter)

    $topPad = 92; $botPad = 82; $leftPad = 78; $rightPad = 34; $gap = 68
    $panelW = ($W - $leftPad - $rightPad - $gap) / 2.0
    $panelH = $H - $topPad - $botPad

    for ($idx = 0; $idx -lt $panels.Count; $idx++) {
        $p = $panels[$idx]
        $px = $leftPad + $idx * ($panelW + $gap)
        $py = $topPad
        $subRows = @($rows | Where-Object { $_.case -eq $p.Key } | Sort-Object { [int]$_.n })
        $rawMax = 0.0
        foreach ($r in $subRows) {
            foreach ($s in $series) {
                $v = [double]$r.($s.Key)
                if ($v -gt $rawMax) { $rawMax = $v }
            }
        }
        $step = if ($rawMax -lt 6) { 1.0 } else { 10.0 }
        $yMax = [Math]::Ceiling(($rawMax * 1.1) / $step) * $step

        $g.FillRectangle($bgBrush, [float]$px, [float]$py, [float]$panelW, [float]$panelH)
        $g.DrawRectangle($borderPen, [float]$px, [float]$py, [float]$panelW, [float]$panelH)
        $g.DrawString($p.Label, $panelFont, $textBrush, [float]($px + $panelW / 2), [float]($py - 24), $sfCenter)

        for ($ti = 0; $ti -le 5; $ti++) {
            $yv = $yMax * $ti / 5.0
            $yy = $py + $panelH - ($yv / $yMax) * $panelH
            $g.DrawLine($gridPen, [float]$px, [float]$yy, [float]($px + $panelW), [float]$yy)
            $g.DrawString(("{0:F1}" -f $yv), $axisFont, $subBrush, [float]($px - 6), [float]$yy, $sfRight)
        }
        foreach ($nv in @(0, 5000, 10000, 15000, 20000)) {
            $xx = $px + ($nv / 20000.0) * $panelW
            $g.DrawLine($vGridPen, [float]$xx, [float]$py, [float]$xx, [float]($py + $panelH))
            $g.DrawString("$nv", $axisFont, $subBrush, [float]$xx, [float]($py + $panelH + 6), $sfCenter)
        }
        $g.DrawString("n (number of intervals)", $labelFont, $textBrush, [float]($px + $panelW / 2), [float]($py + $panelH + 26), $sfCenter)

        foreach ($s in $series) {
            $c = New-Color $s.Color
            $pen = New-Object System.Drawing.Pen($c, 2.5)
            $brush = New-Object System.Drawing.SolidBrush($c)
            $pts = @()
            foreach ($r in $subRows) {
                $xx = [float]($px + ([double]$r.n / 20000.0) * $panelW)
                $yy = [float]($py + $panelH - ([double]$r.($s.Key) / $yMax) * $panelH)
                $pts += [System.Drawing.PointF]::new($xx, $yy)
            }
            if ($pts.Count -ge 2) { $g.DrawLines($pen, [System.Drawing.PointF[]]$pts) }
            foreach ($pt in $pts) { Draw-Marker $g $s.Kind $pt.X $pt.Y $brush $whitePen }
            $pen.Dispose(); $brush.Dispose()
        }
    }

    $state = $g.Save()
    $g.TranslateTransform(22, [float]($topPad + $panelH / 2))
    $g.RotateTransform(-90)
    $g.DrawString("Runtime (ms)", $labelFont, $textBrush, 0, 0, $sfCenter)
    $g.Restore($state)

    $lx = ($W / 2) - 240
    $ly = $H - 26
    for ($i = 0; $i -lt $series.Count; $i++) {
        $s = $series[$i]
        $ox = [float]($lx + $i * 170)
        $c = New-Color $s.Color
        $pen = New-Object System.Drawing.Pen($c, 2.6)
        $brush = New-Object System.Drawing.SolidBrush($c)
        $g.DrawLine($pen, $ox, [float]($ly + 8), [float]($ox + 28), [float]($ly + 8))
        Draw-Marker $g $s.Kind ($ox + 14) ($ly + 8) $brush $whitePen
        $g.DrawString($s.Label, $legendFont, $textBrush, [float]($ox + 35), [float]$ly)
        $pen.Dispose(); $brush.Dispose()
    }

    $bmp.Save((Join-Path $figDir $outFile), [System.Drawing.Imaging.ImageFormat]::Png)
    $g.Dispose(); $bmp.Dispose()
    Write-Host "Saved PNG: $outFile"
}

Render-GapPanels "median" "Median Optimality Gap vs n across Generation Regimes" "Median (OPT / Greedy - 1)" "gap_median_vs_n.png"
Render-GapPanels "max" "Maximum Optimality Gap vs n across Generation Regimes" "Max (OPT / Greedy - 1)" "gap_max_vs_n.png"
Render-ScalingPng "complexity_scaling.png"
