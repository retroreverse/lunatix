"""Regression checks for the polish audit's token and layout coverage rules."""
import unittest
import contextlib, io, shutil, tempfile
from pathlib import Path
import audit_polish as audit

class AuditTests(unittest.TestCase):
    def test_placeholder_families(self):
        for name in ('sub_call','loc_exit','lab_done','arg1','var_2','tmp3','d_text','s_text','g_state','unk_byte','pad12','pad_field'):
            with self.subTest(name=name):
                self.assertIsNotNone(audit.PLACEHOLDER.search(audit.code('int '+name+';')))

    def test_strings_comments_and_character_literals_are_not_identifiers(self):
        text='/* sub_call */ char *message="goto lab_done; var1"; char quote=\'"\'; // tmp1\nint unused_count;'
        self.assertIsNone(audit.PLACEHOLDER.search(audit.code(text)))
        self.assertEqual(len(text),len(audit.code(text)))
        self.assertEqual(text.count('\n'),audit.code(text).count('\n'))

    def test_real_names_are_allowed(self):
        # pad is the exported text-padding helper, not an anonymous layout member.
        for name in ('pad','text1','text2','text3','unused_0d4','game_version','scan_result'):
            self.assertIsNone(audit.PLACEHOLDER.search(name))

    def test_one_line_and_pointer_functions_are_counted(self):
        text='char *name(int n) { return 0; }\nvoid save(void)\n{\n}\nint prototype(void);'
        self.assertEqual([m.group(1) for m in audit.FUNCTION.finditer(audit.code(text))],['name','save'])

    def test_audit_rejects_regression_classes(self):
        # Work on disposable copies so the build inputs never change.
        root=audit.HERE
        with tempfile.TemporaryDirectory(prefix='audit-test-',dir=root) as tmp:
            target=Path(tmp)
            shutil.copytree(root/'src',target/'src')
            for name in ('original_addresses.json','layout_expected.json'):
                shutil.copyfile(root/name,target/name)
            try:
                audit.HERE=target
                with contextlib.redirect_stdout(io.StringIO()):audit.check()
                examples=[
                    ('LUNATIX.C',lambda s:'int tmp1;\n'+s),
                    ('LUNATIX.C',lambda s:__import__('re').sub(r'(goto\s+\w+;\s*/\* )\(sic\)',r'\1unexplained',s,count=1)),
                    ('LUNATIX.C',lambda s:s.replace('Original address:','Unknown address:',1)),
                    ('lunatix.h',lambda s:s.replace('+0x000','+0x001',1)),
                    ('lunatix.h',lambda s:s.replace('struct player {','struct player {\n    int untracked;',1)),
                ]
                for filename,mutate in examples:
                    file=target/'src'/filename;original=file.read_text()
                    with self.subTest(file=filename):
                        file.write_text(mutate(original))
                        with self.assertRaises(AssertionError),contextlib.redirect_stdout(io.StringIO()):audit.check()
                        file.write_text(original)
            finally:audit.HERE=root

if __name__=='__main__':
    unittest.main()
