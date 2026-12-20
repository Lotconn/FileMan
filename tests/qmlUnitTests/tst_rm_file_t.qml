import QtTest

import Lotconn.FileMan as FM
import Lotconn.FileMan

TestCase {
    readonly property rm_file_t c_empty: ({})
    property bool defaultTestsDone: false
    property list<rm_file_t> m_list
    property rm_file_t m_var
    property rm_file_t m_var_cp_1
    property rm_file_t m_var_cp_2

    function cleanup() {
        m_list = [];
        m_var = {};
        m_var_cp_1 = {};
        m_var_cp_2 = {};
    }

    function init_data() {
        return [
            {
                tag: "default",
                status_l: -1,
                status_b: -1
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
        const idx_empty = 0;
        const testingDefaultData = (data.tag === "default");
        const tstData = {
            tag: "test",
            status_l: 3,
            status_b: -30
        };

        m_list.push(c_empty);
        compare(m_list[idx_empty].isNull(), false);

        // JS URL() objects can't be compared object-to-object, since the comparison is about memory
        // address, not the deep contents. Compare their string representations instead, or expect
        // funny results

        if (testingDefaultData) {
            compare(m_list[idx_empty].status_l, data.status_l);
            compare(m_list[idx_empty].status_b, data.status_b);
        } else {
            verify(m_list[idx_empty].status_l !== data.status_l);
            verify(m_list[idx_empty].status_b !== data.status_b);
        }

        m_list.push({
            status_l: data.status_l,
            status_b: data.status_b
        });

        const idx_ctrl = 1;

        m_list.push(m_list[idx_ctrl]);
        m_list.push(m_list[idx_ctrl]);

        const idx_cp_0 = 2;
        const idx_cp_1 = 3;

        // Read tests /////////////////////////////////////

        compare(m_list[idx_ctrl].isNull(), false);
        compare(m_list[idx_ctrl].status_l, data.status_l);
        compare(m_list[idx_ctrl].status_b, data.status_b);

        // Write tests ////////////////////////////////////

        m_list[idx_cp_0].status_l = data.status_l;
        compare(m_list[idx_cp_0].status_l, data.status_l);
        compare(m_list[idx_cp_0], m_list[idx_ctrl]);

        m_list[idx_cp_0].status_l = tstData.status_l;
        compare(m_list[idx_cp_0].status_l, tstData.status_l);
        verify(m_list[idx_cp_0] !== m_list[idx_ctrl]);
        verify(m_list[idx_cp_0] !== m_list[idx_cp_1]);
        verify(m_list[idx_cp_0].status_l !== m_list[idx_ctrl].status_l);
        verify(m_list[idx_cp_0].status_b === m_list[idx_ctrl].status_b);

        m_list[idx_cp_1].status_b = data.status_b;
        compare(m_list[idx_cp_1].status_b, data.status_b);
        compare(m_list[idx_cp_1], m_list[idx_ctrl]);

        m_list[idx_cp_1].status_b = tstData.status_b;
        compare(m_list[idx_cp_1].status_b, tstData.status_b);
        verify(m_list[idx_cp_1] !== m_list[idx_ctrl]);
        verify(m_list[idx_cp_0] !== m_list[idx_cp_1]);
        verify(m_list[idx_cp_1].status_l === m_list[idx_ctrl].status_l);
        verify(m_list[idx_cp_1].status_b !== m_list[idx_ctrl].status_b);
    }

    function test_constructors(data) {

        // Default constructor ////////////////////////////
        if (data.tag === "default") {
            const lc_empty = new FM.rm_file_t;

            compare(lc_empty.isNull(), false);
            compare(lc_empty.status_l, data.status_l);
            compare(lc_empty.status_b, data.status_b);

            return;
        }

        // Constructor with arguments /////////////////////
        let l_var = new FM.rm_file_t(data.status_l, data.status_b);
        const c_var = l_var;

        compare(c_var.isNull(), false);
        compare(c_var.status_l, data.status_l);
        compare(c_var.status_b, data.status_b);
    }

    function test_operators(data) {
        const testingDefaultData = (data.tag === "default");
        const propCount = 2;

        const lc_empty = new FM.rm_file_t;
        const c_ctrl = new FM.rm_file_t(data.status_l, data.status_b);
        let l_emptyList = [];

        for (let i = 0; i < propCount; ++i)
            l_emptyList.push(new FM.rm_file_t);

        // Default construction equality/inequality tests /////

        if (testingDefaultData) {
            if (!defaultTestsDone) {
                compare(lc_empty, lc_empty);
                compare(lc_empty, c_ctrl);

                // Copy assignment with brace instantiation
                compare(c_empty, lc_empty);

                defaultTestsDone = true;
            }
        } else
            verify(lc_empty !== c_ctrl);

        // Equal variable mutation inequality tests ///////////
        l_emptyList[0].status_l = data.status_l;

        if (testingDefaultData) {
            compare(l_emptyList[0], lc_empty);
        } else {
            verify(l_emptyList[0] !== lc_empty);
            compare(l_emptyList[0].status_b, lc_empty.status_b);
        }

        l_emptyList[1].status_b = data.status_b;

        if (testingDefaultData) {
            compare(l_emptyList[1], lc_empty);
        } else {
            verify(l_emptyList[1] !== lc_empty);
            compare(l_emptyList[1].status_l, lc_empty.status_l);
        }

        // Non-const copy assingment operator with equality/inequality tests

        // Copy assignment with brace instantiation
        m_var = ({
                status_l: data.status_l,
                status_b: data.status_b
            });
        m_var_cp_1 = m_var;

        const c_var = m_var;
        const c_var_cp = m_var_cp_1;

        // m_var must not be made null
        compare(m_var.isNull(), false);

        // equality tests
        compare(m_var, c_ctrl);
        compare(m_var, m_var_cp_1);

        // idempotence tests
        compare(m_var, m_var);
        m_var = m_var;
        compare(m_var, m_var_cp_1);

        // inequality tests
        (testingDefaultData) ? verify(m_var === l_emptyList[0]) : verify(m_var !== l_emptyList[0]);
    }

    name: "tst_rm_file_t"
}
