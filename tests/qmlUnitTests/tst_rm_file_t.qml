import QtTest

import Lotconn.FileMan as FM
import Lotconn.FileMan

TestCase {
    readonly property rm_file_t c_empty: ({})
    property rm_file_t m_struct
    property list<rm_file_t> m_struct_list
    property rm_file_t m_var
    property rm_file_t m_var_cp_1
    property rm_file_t m_var_cp_2

    function cleanup() {
        m_var = c_empty;
        m_var_cp_1 = c_empty;
        m_var_cp_2 = c_empty;
    }

    function init_data() {
        return [
            {
                tag: "default",
                status_l: 0,
                status_b: 0
            },
            {
                tag: "control-1",
                status_l: 192,
                status_b: 192
            },
            {
                tag: "control-2",
                status_l: -192,
                status_b: -192
            },
            {
                tag: "control-3",
                status_l: 49152,
                status_b: 49152
            },
            {
                tag: "control-4",
                status_l: -49152,
                status_b: -49152
            },
        ];
    }

    function test_accessMethods(data) {
        let l_var = new FM.rm_file_t;
        const c_var = l_var;

        compare(c_var.isNull(), false);

        if (data.tag === "default") {
            compare(c_var.status_l, data.status_l);
            compare(c_var.status_b, data.status_b);
        }

        l_var.status_l = data.status_l;
        compare(c_var.status_l, data.status_l);

        l_var.status_b = data.status_b;
        compare(c_var.status_b, data.status_b);
    }

    function test_constructors(data) {
        // default constructor test
        if (data.tag === "default") {
            compare(c_empty.isNull(), false);
            compare(c_empty.status_l, data.status_l);
            compare(c_empty.status_b, data.status_b);
            const lc_empty = new FM.rm_file_t;
            compare(lc_empty.isNull(), false);
            compare(lc_empty.status_l, data.status_l);
            compare(lc_empty.status_b, data.status_b);

            return;
        }

        // Structured value property-by-property construction (and assignment) test
        m_struct = ({
                status_l: data.status_l,
                status_b: data.status_b
            });
        compare(m_struct.isNull(), false);
        compare(m_struct.status_l, data.status_l);
        compare(m_struct.status_b, data.status_b);

        // Structured value list construction (and assignment) test
        m_struct_list = [
            {
                status_l: data.status_l,
                status_b: data.status_b
            },
            {
                status_l: -11,
                status_b: 1029
            }
        ];
        compare(m_struct_list.length, 2);
        compare(m_struct_list[0].status_l, data.status_l);
        compare(m_struct_list[0].status_b, data.status_b);
        compare(m_struct_list[1].status_l, -11);
        compare(m_struct_list[1].status_b, 1029);

        // Explicit constructor call test
        let l_var = new FM.rm_file_t(data.status_l, data.status_b);
        const c_var = l_var;

        compare(c_var.isNull(), false);
        compare(c_var.status_l, data.status_l);
        compare(c_var.status_b, data.status_b);
    }

    function test_operators(data) {
        let l_empty = new FM.rm_file_t;
        let l_var = new FM.rm_file_t(data.status_l, data.status_b);

        // default construction equality test
        if (data.tag === "default") {
            compare(c_empty, l_var);
            return;
        }

        // default construction inequality test
        verify(c_empty !== l_var);

        const c_var = new FM.rm_file_t(data.status_l, data.status_b);
        m_var = l_var;

        // data objects equality test

        // mutable vs const
        compare(l_var, c_var);

        // mutable vs mutable; also testing copy-constructor
        compare(l_var, m_var);

        // data objects inequality test

        // mutable vs const
        verify(l_var !== c_empty);

        // mutable vs mutable
        verify(l_var != l_empty);
    }

    function test_splitIdentity(data) {
        let l_var = new FM.rm_file_t(data.status_l, data.status_b);
        m_var_cp_1 = l_var;
        m_var_cp_2 = l_var;
        const c_var = l_var;
        const c_var_cp_1 = m_var_cp_1;

        compare(l_var, m_var_cp_1);
        compare(l_var, m_var_cp_2);

        m_var_cp_1.status_l = 3;

        compare(l_var, m_var_cp_2);
        verify(l_var != m_var_cp_1);

        verify(c_var.status_l != c_var_cp_1.status_l);
        compare(c_var.status_b, c_var_cp_1.status_b);
    }

    name: "tst_rm_file_t"
}
