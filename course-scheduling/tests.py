"""可选验收脚本：Python 3.9+，只写临时副本。"""
from pathlib import Path
import csv, shutil, subprocess, tempfile

root = Path(__file__).resolve().parent
with tempfile.TemporaryDirectory() as temp:
    base = Path(temp)
    exe = base / 'schedule.exe'
    shutil.copy(root/'schedule.exe', exe)
    shutil.copytree(root/'cases', base/'cases')
    state = base/'data/current.txt'
    def run(title, keys, *expected, code=0):
        p = subprocess.run([str(exe)], cwd=base, input=keys.replace(' ', '\n')+'\n',
                           encoding='utf8', capture_output=True, timeout=20)
        text = p.stdout+p.stderr
        assert p.returncode == code and all(x in text for x in expected), text
        print('通过：'+title+'  '+', '.join(expected))
        return text
    def verify_csv():
        with (base/'schedule.csv').open(encoding='utf-8-sig') as f:
            rows=list(csv.DictReader(f))
        assert len(rows)==7 and {int(x['课程编号']) for x in rows}==set(range(1,8))
        for key in ['教师','班级','教室']:
            assert len({(x['时段'],x[key]) for x in rows})==7
        assert all(int(x['人数'])<=int(x['容量']) for x in rows)
        assert all((x['课程编号'] in ('3','7'))==(x['教室']=='实验室B301') for x in rows)
        print('通过：CSV 七门课程逐项复查')
    run('缺失存档、空数据和非法输入','abc 2 6 0','未找到存档','非负整数','请先录入','没有课程')
    state.parent.mkdir(exist_ok=True)
    shutil.copyfile(root/'cases/1.txt',state)
    run('正常排课','10 2 6 7 5 0','节点 8，撤销 0','完整课表检查通过','已导出','已保存')
    verify_csv()
    run('读取存档及筛选','3 1 1 3 2 1 3 3 3 3 4 1 0','已排 7 / 7','张老师','人工智能2401','实验室B301','周一第1节')
    for mode, ids in [(1,{1,5}),(2,{1,2,7}),(3,{1,2,5}),(4,{1,3,6})]:
        text=run('筛选模式'+str(mode),f'3 {mode} 1 0','周一')
        assert {int(line.split('#')[1].split()[0]) for line in text.splitlines() if '#' in line}==ids
    run('资源紧张' ,'8 3 y 10 2 6 7 0','节点 8，撤销 0','完整课表检查通过')
    verify_csv()
    assert (base/'schedule.csv').read_bytes()==(root/'sample.csv').read_bytes()
    run('确实无解，保留原手排','8 2 y 9 1 1 1 10 2 4 7 0','节点 69，撤销 68','节点 9，撤销 8','无解','7 门课只有 6 个位置','人工智能2401 需要 3 个时段','已排 1 / 7','尚未安排')
    before=state.read_bytes()
    for name,keys,msg in [('容量','9 4 3 2','容量不足'),('类型','9 3 1 2','教室类型不符'),
                          ('教师','9 5 2 1','教师冲突'),('班级','9 2 2 1','班级冲突'),('教室','9 4 1 1','教室冲突'),
                          ('重复时间','1 1 4 21 1 1','时段重复'),('删除教师','1 3 1 1','教师或班级不存在'),
                          ('删除教室','1 3 3 1','教室或时段不存在'),('重复编号','1 1 1 1 Lee','编号重复'),
                          ('修改班级人数','1 2 2 1 AI 10','选课人数不合法')]:
        run(name,keys+' 0',msg)
        assert state.read_bytes()==before
    run('新增及修改','1 1 4 9 3 3 1 2 4 9 4 4 0','通过检查')
    assert 'S|9|4|4' in state.read_text(encoding='utf8')
    run('删除和撤销','1 3 4 9 9 1 0 4 0','已排 0 / 7')
    assert 'S|9|' not in state.read_text(encoding='utf8')
    state.write_bytes(before+b'T|x|Bad\n')
    run('坏档不覆盖','0','存档未改动','非负整数',code=1)
    assert state.read_bytes()==before+b'T|x|Bad\n'
    # 九门同教师课程争用八个时段，超过 20 万个节点。
    lines=['Schedule/1','T|1|Li','G|1|G|10','R|1|A|10|Lab','R|2|B|10|Lab']
    lines += [f'S|{i}|1|{i}' for i in range(1,9)]
    lines += [f'C|{i}|C{i}|1|1|10|Lab|0|0' for i in range(1,10)]
    state.write_text('\n'.join(lines),encoding='utf8')
    text=run('搜索上限','2 0','尚未找到解','节点 200000')
    assert '无解' not in text

    # 同一时段只有实验室能上B。编号法先把不限的A放进实验室后必须回退。
    state.write_text('''Schedule/1
T|1|Li
T|2|Chen
G|1|X|30
G|2|Y|30
R|1|Lab|30|实验
R|2|A|30|普通
S|1|1|1
C|1|A|1|1|30|不限|0|0
C|2|B|2|2|30|实验|0|0
''',encoding='utf8')
    run('回退后成功','10 2 6 0','节点 4，撤销 1','节点 3，撤销 0','完整课表检查通过')

    run('删除在用班级','1 3 2 1 0','教师或班级不存在')
    run('删除在用时段','1 3 4 1 0','教室或时段不存在')
    run('同班重复课程','1 1 5 3 A 1 1 30 不限 0','同班课程重复')
    run('时段越界','1 1 4 2 8 1 0','时段重复或越界')
    run('取消切换不覆盖原表','8 2 n 6 0','完整课表检查通过')
    run('教师负荷诊断','9 2 0 1 2 5 2 B 1 2 30 实验 2 0','Li 需要 2 个时段，只有 1 个')
    run('教室类型缺口诊断','1 2 5 2 B 2 2 30 机房 2 0','B：没有同时满足容量和类型的教室')
