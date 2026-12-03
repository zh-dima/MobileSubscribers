"""Console integration checks. Run with the path to the built executable."""
import pathlib
import subprocess
import sys
import tempfile

BINARY = str(pathlib.Path(sys.argv[1]).resolve())
LOGIN = ['1', 'admin', 'secret']
ADMIN = ['admin', 'secret', '0']
COUNT = 0


def run(folder, lines, success=True):
    result = subprocess.run([BINARY, '--data-dir', str(folder)],
                            input='\n'.join(lines) + '\n', text=True,
                            capture_output=True, timeout=10)
    assert (result.returncode == 0) == success, result.stdout + result.stderr
    return result.stdout + result.stderr


def check(name, condition):
    global COUNT
    assert condition, name
    COUNT += 1
    print('PASS:', name)


with tempfile.TemporaryDirectory() as temp:
    folder = pathlib.Path(temp)
    output = run(folder, ADMIN)
    check('first launch creates administrator and subscriber files',
          'Администратор создан' in output and (folder / 'users.txt').exists()
          and (folder / 'subscribers.txt').exists())
    check('invalid password denies entry',
          'Неверный логин или пароль' in run(folder, ['1', 'admin', 'bad', '0']))
    check('empty database gives zero result',
          'Общее количество абонентов: 0' in run(folder, LOGIN + ['1', '7', '2022', '0', '0', '0']))

    records = [('Петров Петр Петрович', '+375291111111', '2021', 'Базовый'),
               ('Иванова Анна Сергеевна', '+375292222222', '2022', 'Семейный'),
               ('Сидоров Олег Иванович', '+375293333333', '2024', 'Базовый')]
    lines = LOGIN + ['1']
    for record in records:
        lines += ['2', *record]
    output = run(folder, lines + ['0', '0', '0'])
    check('three Cyrillic records are persisted', output.count('Изменения сохранены') == 3)
    output = run(folder, LOGIN + ['1', '7', '2022', '0', '0', '0'])
    check('inclusive year boundary survives restart',
          'Общее количество абонентов: 2' in output and 'Иванова' in output
          and 'Сидоров' in output and 'Петров Петр' not in output)

    for field, query in [('1', 'Иванова'), ('2', '222222'), ('3', '2022'), ('4', 'Семейный')]:
        output = run(folder, LOGIN + ['1', '5', field, query, '0', '0', '0'])
        check('search field ' + field, 'Количество записей: 1' in output and 'Иванова' in output)
    output = run(folder, LOGIN + ['1', '5', '1', 'Отсутствует', '0', '0', '0'])
    check('empty search reports no matches', 'Ничего не найдено' in output)

    for field in ['1', '2', '3', '4']:
        for direction in ['1', '2']:
            output = run(folder, LOGIN + ['1', '6', field, direction, '0', '0', '0'])
            ordered = sorted(records, key=lambda row: int(row[2]) if field == '3' else row[int(field) - 1],
                             reverse=direction == '2')
            positions = [output.index(row[0]) for row in ordered]
            check('sort field ' + field + ', direction ' + direction, positions == sorted(positions))

    users_before = (folder / 'users.txt').read_bytes()
    output = run(folder, LOGIN + ['2', '4', '1', '0', '0', '0'])
    check('administrator cannot delete own account',
          'Удаление собственной' in output and (folder / 'users.txt').read_bytes() == users_before)
    output = run(folder, LOGIN + ['2', '3', '1', 'admin', 'secret', '0', '0', '0', '0'])
    check('last administrator cannot be demoted',
          'последнего администратора' in output and (folder / 'users.txt').read_bytes() == users_before)
    output = run(folder, LOGIN + ['2', '2', 'reader', 'readerpass', '0', '0', '0', '0'])
    check('administrator registers regular user', 'Изменения сохранены' in output)
    output = run(folder, ['1', 'reader', 'readerpass', '1', '2', '3', '4', '7', '2022', '0', '0', '0'])
    check('regular user cannot mutate subscribers but can run report',
          output.count('Недоступный пункт') == 3 and 'Общее количество абонентов: 2' in output)
    output = run(folder, LOGIN + ['2', '2', 'reader', 'other', '0', '0', '0', '0'])
    check('duplicate login rejected', 'Этот логин уже занят' in output)

    before = (folder / 'subscribers.txt').read_bytes()
    output = run(folder, LOGIN + ['1', '4', '99', '1', '0', '0', '0', '0'])
    check('out-of-range selection and cancelled deletion preserve file',
          'целое число' in output and 'Действие отменено' in output
          and before == (folder / 'subscribers.txt').read_bytes())
    output = run(folder, LOGIN + ['1', '2', *records[0], '0', '0', '0'])
    check('duplicate subscriber phone rejected',
          'таким телефоном уже существует' in output and before == (folder / 'subscribers.txt').read_bytes())
    output = run(folder, LOGIN + ['1', '2', '0', '0', '0', '0'])
    check('cancelled creation leaves file unchanged', before == (folder / 'subscribers.txt').read_bytes())
    output = run(folder, LOGIN + ['1', '7', 'abc', '-2', '9999', '2022', '0', '0', '0'])
    check('invalid numeric input is retried', output.count('целое число') == 3)
    output = run(folder, LOGIN + ['1', '2', 'Новый Абонент', 'abc', '+375294444444', '2020', 'Тест', '0', '0', '0'])
    check('invalid phone is retried', 'Телефон должен содержать' in output and 'Изменения сохранены' in output)
    output = run(folder, LOGIN + ['1', '3', '4', 'Новый Абонент', '+375294444444', '2023', 'Обновленный', '0', '0', '0'])
    check('subscriber editing persists', 'Обновленный' in (folder / 'subscribers.txt').read_text())
    output = run(folder, LOGIN + ['1', '4', '4', '1', '0', '0', '0'])
    check('confirmed deletion persists', 'Новый Абонент' not in (folder / 'subscribers.txt').read_text())
    output = run(folder, LOGIN + ['2', '3', '2', 'reader2', 'newpass', '0', '0', '0', '0'])
    check('account editing updates credentials', '"reader2" "newpass"' in (folder / 'users.txt').read_text())
    output = run(folder, LOGIN + ['2', '4', '2', '0', '0', '0', '0'])
    check('account deletion can be cancelled', 'reader2' in (folder / 'users.txt').read_text())
    output = run(folder, LOGIN + ['2', '4', '2', '1', '0', '0', '0'])
    check('account deletion persists', 'reader2' not in (folder / 'users.txt').read_text())

    # A directory at the temporary-file path simulates an inaccessible save target.
    before = (folder / 'subscribers.txt').read_bytes()
    (folder / 'subscribers.txt.tmp').mkdir()
    (folder / 'subscribers.txt.tmp' / 'block').write_text('block')
    output = run(folder, LOGIN + ['1', '4', '1', '1', '1', '0', '0', '0'])
    check('failed save preserves both file and in-memory records',
          'Не удалось сохранить файл' in output and 'Количество записей: 3' in output
          and (folder / 'subscribers.txt').read_bytes() == before)

    # A second process may read no data while the first process owns the lock.
    process = subprocess.Popen([BINARY, '--data-dir', str(folder)], stdin=subprocess.PIPE,
                               stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    try:
        prompt = ''
        while not prompt.endswith('Выберите пункт: '):
            char = process.stdout.read(1)
            assert char, prompt
            prompt += char
        output = run(folder, ['0'], success=False)
        check('concurrent instance is rejected', 'уже используется' in output)
    finally:
        process.communicate('0\n', timeout=10)

    (folder / 'subscribers.txt').write_text('broken file\n')
    output = run(folder, ['0'], success=False)
    check('corrupt subscriber file is preserved',
          'Некорректный формат' in output and (folder / 'subscribers.txt').read_text() == 'broken file\n')
    (folder / 'subscribers.txt').write_text('MOBILE_SUBSCRIBERS_V1\n')
    (folder / 'users.txt').write_text('MOBILE_USERS_V1\n"reader" "pass" 0\n')
    output = run(folder, ['0'], success=False)
    check('account file without administrator is rejected', 'Некорректный формат' in output)

with tempfile.TemporaryDirectory() as temp:
    folder = pathlib.Path(temp)
    output = run(folder, ['0'], success=False)
    check('cancelled initial setup creates no account file', not (folder / 'users.txt').exists())
    output = run(folder, [])
    check('end of input terminates without an input loop', 'Ввод завершен' in output)

print(f'All {COUNT} checks passed.')
