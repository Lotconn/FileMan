import QtTest

import Lotconn.FileMan as FM
import Lotconn.FileMan

TestCase {
    readonly property add_file_t c_empty: ({})
    property add_file_t m_struct
    property list<add_file_t> m_struct_list
    property add_file_t m_var
    property add_file_t m_var_cp_1
    property add_file_t m_var_cp_2

    function cleanup() {
        m_var = c_empty;
        m_var_cp_1 = c_empty;
        m_var_cp_2 = c_empty;
    }

    function init_data() {
        return [
            {
                tag: "default",
                status: 0,
                location: "",
                id: ""
            },
            {
                tag: "control-1",
                status: 10,
                location: new URL("https://lotconn.org"),
                id: "7fd35baf"
            },
            {
                tag: "control-2",
                status: -32767,
                location: new URL("https://qt.io"),
                id: "8097679f00da48609eac331bdce7cc85"
            },
        ];
    }

    function test_accessMethods(data) {
        let l_var = new FM.add_file_t;
        const c_var = l_var;

        compare(c_var.isNull(), false);

        // JS URL() objects can't be compared object-to-object, since the comparison is about memory
        // address, not the deep contents. Compare their string representations instead, or expect
        // funny results

        if (data.tag === "default") {
            compare(c_var.status, data.status);
            compare(c_var.location.toString(), data.location.toString());
            compare(c_var.id, data.id);
        }

        l_var.status = data.status;
        compare(c_var.status, data.status);

        l_var.location = data.location;
        compare(c_var.location.toString(), data.location.toString());

        l_var.id = data.id;
        compare(c_var.id, data.id);
    }

    function test_constructors(data) {
        // default constructor tests
        if (data.tag === "default") {
            compare(c_empty.isNull(), false);
            compare(c_empty.status, data.status);
            compare(c_empty.location.toString(), data.location.toString());
            compare(c_empty.id, data.id);

            const lc_empty = new FM.add_file_t;
            compare(lc_empty.isNull(), false);
            compare(lc_empty.status, data.status);
            compare(lc_empty.location.toString(), data.location.toString());
            compare(lc_empty.id, data.id);

            return;
        }

        // Structured value property-by-property construction (and assignment) test
        m_struct = ({
                status: data.status,
                location: data.location,
                id: data.id
            });
        compare(m_struct.isNull(), false);
        compare(m_struct.status, data.status);
        compare(m_struct.location.toString(), data.location.toString());
        compare(m_struct.id, data.id);

        // Structured value list construction (and assignment) test
        m_struct_list = [
            {
                status: data.status,
                location: data.location,
                id: data.id
            },
            {
                status: 1,
                location: new URL("https://example.com"),
                id: "test-id"
            }
        ];
        compare(m_struct_list.length, 2);
        compare(m_struct_list[0].status, data.status);
        compare(m_struct_list[0].location.toString(), data.location.toString());
        compare(m_struct_list[0].id, data.id);
        compare(m_struct_list[1].status, 1);

        // Explicit constructor call test
        let l_var = new FM.add_file_t(data.status, data.location, data.id);
        const c_var = l_var;

        compare(c_var.isNull(), false);
        compare(c_var.status, data.status);
        compare(c_var.location.toString(), data.location.toString());
        compare(c_var.id, data.id);
    }

    function test_operators(data) {
        let l_empty = new FM.add_file_t;
        let l_var = new FM.add_file_t(data.status, data.location, data.id);

        // default construction equality test
        if (data.tag === "default") {
            compare(c_empty, l_var);
            return;
        }

        // default construction inequality test
        verify(c_empty !== l_var);

        const c_var = new FM.add_file_t(data.status, data.location, data.id);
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
        let l_var = new FM.add_file_t(data.status, data.location, data.id);
        m_var_cp_1 = l_var;
        m_var_cp_2 = l_var;
        const c_var = l_var;
        const c_var_cp_1 = m_var_cp_1;

        compare(l_var, m_var_cp_1);
        compare(l_var, m_var_cp_2);

        m_var_cp_1.status = 3;

        compare(l_var, m_var_cp_2);
        verify(l_var != m_var_cp_1);

        verify(c_var.status != c_var_cp_1.status);
        compare(c_var.location.toString(), c_var_cp_1.location.toString());
        compare(c_var.id, c_var_cp_1.id);
    }

    name: "tst_add_file_t"
}
