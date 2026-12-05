param([Parameter(Mandatory=$true)][string]$Binary)
$ErrorActionPreference = 'Stop'
$Binary = (Resolve-Path -LiteralPath $Binary).Path
$script:count = 0
$login = @('1', 'admin', 'secret')
$back = @('0', '0', '0')
$folder = Join-Path ([IO.Path]::GetTempPath()) ('MobileSubscribers-check-' + [guid]::NewGuid())
New-Item -ItemType Directory -Path $folder | Out-Null
$utf8 = [Text.UTF8Encoding]::new($false)

function Run-Program([string[]]$Lines, [bool]$Success = $true) {
    $info = [Diagnostics.ProcessStartInfo]::new()
    $info.FileName = $Binary
    $info.WorkingDirectory = $folder
    $info.UseShellExecute = $false
    $info.CreateNoWindow = $true
    $info.RedirectStandardInput = $true
    $info.RedirectStandardOutput = $true
    $info.RedirectStandardError = $true
    $info.StandardOutputEncoding = $utf8
    $info.StandardErrorEncoding = $utf8
    $process = [Diagnostics.Process]::Start($info)
    $output = $process.StandardOutput.ReadToEndAsync()
    $errors = $process.StandardError.ReadToEndAsync()
    $inputBytes = $utf8.GetBytes(($Lines -join "`n") + "`n")
    $process.StandardInput.BaseStream.Write($inputBytes, 0, $inputBytes.Length)
    $process.StandardInput.BaseStream.Flush()
    $process.StandardInput.Close()
    if (!$process.WaitForExit(10000)) { $process.Kill(); throw 'Program timed out' }
    $text = $output.Result + $errors.Result
    $code = $process.ExitCode
    $process.Dispose()
    if (($code -eq 0) -ne $Success) { throw "Unexpected exit code $code`n$text" }
    return $text
}

function Check([string]$Name, [bool]$Condition) {
    if (!$Condition) { throw "FAILED: $Name" }
    $script:count++
    Write-Output "PASS: $Name"
}

function Read-Data([string]$Name) {
    return [IO.File]::ReadAllText((Join-Path $folder $Name), $utf8).Replace("`r`n", "`n")
}

try {
    $out = Run-Program @('admin', 'secret', '0')
    Check 'First administrator and empty subscriber database' ($out.Contains('Администратор создан') -and (Read-Data 'subscribers.txt') -eq "0`n")
    $out = Run-Program (@('1', 'admin', 'wrong') + $login + $back)
    Check 'Failed login can be retried' ($out.Contains('Неверный логин') -and $out.Contains('МЕНЮ АДМИНИСТРАТОРА'))
    $out = Run-Program ($login + @('1', '7', '2022') + $back)
    Check 'Empty year selection reports zero and no matches' ($out.Contains('Ничего не найдено') -and $out.Contains('Общее количество абонентов: 0'))

    $records = @(
        @('Петров', 'Петр', 'Петрович', '+375291111111', '2021', 'Базовый'),
        @('Иванова', 'Анна', 'Сергеевна', '+375292222222', '2022', 'Семейный'),
        @('Сидоров', 'Олег', 'Иванович', '+375293333333', '2024', 'Базовый')
    )
    $lines = $login + @('1')
    foreach ($record in $records) { $lines += @('2') + $record }
    $out = Run-Program ($lines + $back)
    Check 'Separate name fields persist for three subscribers' ((([regex]::Matches($out, 'Изменения сохранены')).Count -eq 3) -and (Read-Data 'subscribers.txt').Contains("Иванова`nАнна`nСергеевна`n"))
    $out = Run-Program ($login + @('1', '7', '2022') + $back)
    Check 'Year boundary includes equal and later years after restart' ($out.Contains('Общее количество абонентов: 2') -and $out.Contains('Иванова') -and $out.Contains('Сидоров') -and !$out.Contains('ФИО: Петров'))
    $out = Run-Program ($login + @('1', '7', '2025') + $back)
    Check 'No subscribers since requested year' ($out.Contains('Ничего не найдено') -and $out.Contains('Общее количество абонентов: 0'))

    foreach ($case in @(@('1','Иван'), @('2','222222'), @('3','Семейн'))) {
        $out = Run-Program ($login + @('1','5') + $case + $back)
        Check ('Substring search field ' + $case[0]) ($out.Contains('Количество записей: 1') -and $out.Contains('Иванова'))
    }
    foreach ($query in @('Анна', 'иванова')) {
        $out = Run-Program ($login + @('1','5','1',$query) + $back)
        Check ('Surname search respects field and case: ' + $query) ($out.Contains('Ничего не найдено'))
    }
    foreach ($field in @('1','2','3')) {
        foreach ($direction in @('1','2')) {
            $out = Run-Program ($login + @('1','6',$field,$direction) + $back)
            if ($field -eq '1') { $names = @('Иванова','Петров','Сидоров') }
            else { $names = @('Петров','Иванова','Сидоров') }
            if ($direction -eq '2') { [array]::Reverse($names) }
            $positions = @($names | ForEach-Object { $out.IndexOf('ФИО: ' + $_) })
            Check "Sort field $field direction $direction" ($positions[0] -ge 0 -and $positions[0] -lt $positions[1] -and $positions[1] -lt $positions[2])
        }
    }
    $out = Run-Program ($login + @('1','1') + $back)
    Check 'Sorted order is saved on exit' ($out.IndexOf('ФИО: Сидоров') -lt $out.IndexOf('ФИО: Петров'))
    # Restore insertion order for subsequent numbered editing scenarios.
    $null = Run-Program ($login + @('1','6','2','1') + $back)
    $before = Read-Data 'subscribers.txt'
    $out = Run-Program ($login + @('1','2') + $records[0] + $back)
    Check 'Duplicate phone is rejected' ($out.Contains('таким телефоном уже существует') -and (Read-Data 'subscribers.txt') -eq $before)
    foreach ($cancel in @(@('0'), @('Фамилия','0'), @('Фамилия','Имя','0'))) {
        $null = Run-Program ($login + @('1','2') + $cancel + $back)
        Check ('Cancellation during name input: ' + $cancel.Count) ((Read-Data 'subscribers.txt') -eq $before)
    }
    $out = Run-Program ($login + @('1','7','abc','-2','9999','2022') + $back)
    Check 'Invalid years are retried' (([regex]::Matches($out, 'Введите целое число')).Count -eq 3)
    $out = Run-Program ($login + @('1','2','','Новый','Абонент','Тестович','abc','+375294444444','2020','Тест') + $back)
    Check 'Empty name and invalid phone are retried' ($out.Contains('Введите непустую строку') -and $out.Contains('Телефон должен содержать') -and $out.Contains('Изменения сохранены'))
    $out = Run-Program ($login + @('1','3','4','Новый','Абонент','Тестович','+375294444444','2023','Обновленный') + $back)
    Check 'Subscriber editing persists' ((Read-Data 'subscribers.txt').Contains("2023`nОбновленный`n"))
    $before = Read-Data 'subscribers.txt'
    $out = Run-Program ($login + @('1','4','99','4','0') + $back)
    Check 'Invalid selection and cancelled deletion preserve data' ($out.Contains('Введите целое число') -and (Read-Data 'subscribers.txt') -eq $before)
    $null = Run-Program ($login + @('1','4','4','1') + $back)
    Check 'Confirmed subscriber deletion persists' (!(Read-Data 'subscribers.txt').Contains('Новый'))

    $usersBefore = Read-Data 'users.txt'
    $out = Run-Program ($login + @('2','4','1') + $back)
    Check 'Own account deletion is blocked' ($out.Contains('Удаление собственной') -and (Read-Data 'users.txt') -eq $usersBefore)
    $out = Run-Program ($login + @('2','3','1','admin','secret','0') + $back)
    Check 'Last administrator cannot be demoted' ($out.Contains('последнего администратора') -and (Read-Data 'users.txt') -eq $usersBefore)
    $null = Run-Program ($login + @('2','2','reader','pass','0') + $back)
    $out = Run-Program ($login + @('2','2','reader','other','0') + $back)
    Check 'Duplicate login is rejected' ($out.Contains('Этот логин уже занят'))
    $out = Run-Program (@('1','reader','pass','1','2','3','4','7','2022') + $back)
    Check 'User cannot mutate subscribers but can run assignment' (([regex]::Matches($out,'Недоступный пункт')).Count -eq 3 -and $out.Contains('Общее количество абонентов: 2'))
    $null = Run-Program ($login + @('2','3','2','reader2','newpass','0') + $back)
    Check 'Account editing persists' ((Read-Data 'users.txt').Contains("reader2`nnewpass`n"))
    $null = Run-Program ($login + @('2','4','2','0') + $back)
    Check 'Account deletion can be cancelled' ((Read-Data 'users.txt').Contains('reader2'))
    $null = Run-Program ($login + @('2','4','2','1') + $back)
    Check 'Account deletion persists' (!(Read-Data 'users.txt').Contains('reader2'))
    $out = Run-Program ($login + @('2','3','1','renamed','newsecret','1','4','1') + $back)
    Check 'Self rename updates current identity' ($out.Contains('Удаление собственной') -and (Read-Data 'users.txt').Contains("renamed`nnewsecret`n"))
    $login = @('1','renamed','newsecret')
    $null = Run-Program ($login + @('2','2','admin2','pass2','1') + $back)
    $out = Run-Program ($login + @('2','3','1','renamed','newsecret','0','1','2','3','4','7','2022') + $back)
    Check 'Self demotion immediately removes administrative access' ($out.Contains('МЕНЮ ПОЛЬЗОВАТЕЛЯ') -and ([regex]::Matches($out,'Недоступный пункт')).Count -eq 3)
    $login = @('1','admin2','pass2')

    $fixture = "1`r`nПетров`r`nПетр`r`nПетрович`r`n+375291111111`r`n2021`r`nБазовый`r`n"
    [IO.File]::WriteAllText((Join-Path $folder 'subscribers.txt'), $fixture, $utf8)
    $out = Run-Program ($login + @('1','1') + $back)
    Check 'Line-based fields and CRLF load correctly' ($out.Contains('ФИО: Петров Петр Петрович'))
    $before = Read-Data 'subscribers.txt'
    $readOnlyFile = Join-Path $folder 'subscribers.txt'
    [IO.File]::SetAttributes($readOnlyFile, [IO.FileAttributes]::ReadOnly)
    try {
        $out = Run-Program ($login + @('1','4','1','1','1') + $back) $false
        Check 'Failed opening for save preserves memory and disk' ($out.Contains('Не удалось сохранить файл') -and $out.Contains('ФИО: Петров') -and (Read-Data 'subscribers.txt') -eq $before)
    }
    finally { [IO.File]::SetAttributes($readOnlyFile, [IO.FileAttributes]::Normal) }

    [IO.File]::WriteAllText((Join-Path $folder 'subscribers.txt'), "broken`n", $utf8)
    $out = Run-Program @('0') $false
    Check 'Corrupt file is reported and preserved' ($out.Contains('Некорректный формат') -and (Read-Data 'subscribers.txt') -eq "broken`n")
    [IO.File]::WriteAllText((Join-Path $folder 'subscribers.txt'), "1`nПетров`n", $utf8)
    $out = Run-Program @('0') $false
    Check 'Truncated subscriber record is rejected' ($out.Contains('Некорректный формат'))
    [IO.File]::WriteAllText((Join-Path $folder 'subscribers.txt'), "0`n", $utf8)
    [IO.File]::WriteAllText((Join-Path $folder 'users.txt'), "1`nreader`npass`n0`n", $utf8)
    $out = Run-Program @('0') $false
    Check 'Account file without administrator is rejected' ($out.Contains('Некорректный формат'))
    [IO.File]::WriteAllText((Join-Path $folder 'users.txt'), "1`nadmin`nsecret`n1`n", $utf8)
    $out = Run-Program @()
    Check 'End of input exits without looping' ($out.Contains('Работа программы завершена'))
    Write-Output "All $script:count checks passed. Temporary data: $folder"
}
finally {
    # Keep temporary fixtures for inspection. No application data is used.
}
