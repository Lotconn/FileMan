import QtTest

import Lotconn.FileMan as FM
import Lotconn.FileMan

TestCase {
    readonly property add_file_t c_empty: ({})
    property bool defaultTestsDone: false
    property list<add_file_t> m_list
    property add_file_t m_var
    property add_file_t m_var_cp_1
    property add_file_t m_var_cp_2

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
                status: -1,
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
        const idx_empty = 0;
        const testingDefaultData = (data.tag === "default");
        const tstData = {
            tag: "test",
            status: 3,
            location: "samba://nowhere.dir/",
            id: "nowhere share"
        };

        m_list.push(c_empty);
        compare(m_list[idx_empty].isNull(), false);

        // JS URL() objects can't be compared object-to-object, since the comparison is about memory
        // address, not the deep contents. Compare their string representations instead, or expect
        // funny results

        if (testingDefaultData) {
            compare(m_list[idx_empty].status, data.status);
            compare(m_list[idx_empty].location.toString(), data.location.toString());
            compare(m_list[idx_empty].id, data.id);
        } else {
            verify(m_list[idx_empty].status !== data.status);
            verify(m_list[idx_empty].location.toString() !== data.location.toString());
            verify(m_list[idx_empty].id !== data.id);
        }

        m_list.push({
            status: data.status,
            location: data.location,
            id: data.id
        });

        const idx_ctrl = 1;

        m_list.push(m_list[idx_ctrl]);
        m_list.push(m_list[idx_ctrl]);
        m_list.push(m_list[idx_ctrl]);

        const idx_cp_0 = 2;
        const idx_cp_1 = 3;
        const idx_cp_2 = 4;

        // Read tests /////////////////////////////////////

        compare(m_list[idx_ctrl].isNull(), false);
        compare(m_list[idx_ctrl].status, data.status);
        compare(m_list[idx_ctrl].location.toString(), data.location.toString());
        compare(m_list[idx_ctrl].id, data.id);

        // Write tests ////////////////////////////////////

        m_list[idx_cp_0].status = data.status;
        compare(m_list[idx_cp_0].status, data.status);
        compare(m_list[idx_cp_0], m_list[idx_ctrl]);

        m_list[idx_cp_0].status = tstData.status;
        compare(m_list[idx_cp_0].status, tstData.status);
        verify(m_list[idx_cp_0] !== m_list[idx_ctrl]);
        verify(m_list[idx_cp_0] !== m_list[idx_cp_1]);
        verify(m_list[idx_cp_0] !== m_list[idx_cp_2]);
        verify(m_list[idx_cp_0].status !== m_list[idx_ctrl].status);
        verify(m_list[idx_cp_0].location === m_list[idx_ctrl].location);
        verify(m_list[idx_cp_0].id === m_list[idx_ctrl].id);

        m_list[idx_cp_1].location = data.location;
        compare(m_list[idx_cp_1].location.toString(), data.location.toString());
        compare(m_list[idx_cp_1], m_list[idx_ctrl]);

        m_list[idx_cp_1].location = tstData.location;
        compare(m_list[idx_cp_1].location.toString(), tstData.location.toString());
        verify(m_list[idx_cp_1] !== m_list[idx_ctrl]);
        verify(m_list[idx_cp_1] !== m_list[idx_cp_0]);
        verify(m_list[idx_cp_1] !== m_list[idx_cp_2]);
        verify(m_list[idx_cp_1].status === m_list[idx_ctrl].status);
        verify(m_list[idx_cp_1].location !== m_list[idx_ctrl].location);
        verify(m_list[idx_cp_1].id === m_list[idx_ctrl].id);

        m_list[idx_cp_2].id = data.id;
        compare(m_list[idx_cp_2].id, data.id);
        compare(m_list[idx_cp_2], m_list[idx_ctrl]);

        m_list[idx_cp_2].id = tstData.id;
        compare(m_list[idx_cp_2].id, tstData.id);
        verify(m_list[idx_cp_2] !== m_list[idx_ctrl]);
        verify(m_list[idx_cp_2] !== m_list[idx_cp_0]);
        verify(m_list[idx_cp_2] !== m_list[idx_cp_1]);
        verify(m_list[idx_cp_2].status === m_list[idx_ctrl].status);
        verify(m_list[idx_cp_2].location === m_list[idx_ctrl].location);
        verify(m_list[idx_cp_2].id !== m_list[idx_ctrl].id);
    }

    function test_constructors(data) {

        // Default constructor ////////////////////////////
        if (data.tag === "default") {
            const lc_empty = new FM.add_file_t;

            compare(lc_empty.isNull(), false);
            compare(lc_empty.status, data.status);
            compare(lc_empty.location.toString(), data.location.toString());
            compare(lc_empty.id, data.id);

            return;
        }

        // Constructor with arguments /////////////////////
        let l_var = new FM.add_file_t(data.status, data.location, data.id);
        const c_var = l_var;

        compare(c_var.isNull(), false);
        compare(c_var.status, data.status);
        compare(c_var.location.toString(), data.location.toString());
        compare(c_var.id, data.id);
    }

    function test_operators(data) {
        const testingDefaultData = (data.tag === "default");
        const propCount = 3;

        const lc_empty = new FM.add_file_t;
        const c_ctrl = new FM.add_file_t(data.status, data.location, data.id);
        let l_emptyList = [];

        for (let i = 0; i < propCount; ++i)
            l_emptyList.push(new FM.add_file_t);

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
        l_emptyList[0].status = data.status;

        if (testingDefaultData) {
            compare(l_emptyList[0], lc_empty);
        } else {
            verify(l_emptyList[0] !== lc_empty);
            compare(l_emptyList[0].location.toString(), lc_empty.location.toString());
            compare(l_emptyList[0].id, lc_empty.id);
        }

        l_emptyList[1].location = data.location;

        if (testingDefaultData) {
            compare(l_emptyList[1], lc_empty);
        } else {
            verify(l_emptyList[1] !== lc_empty);
            compare(l_emptyList[1].status, lc_empty.status);
            compare(l_emptyList[1].id, lc_empty.id);
        }

        l_emptyList[2].id = data.id;

        if (testingDefaultData) {
            compare(l_emptyList[2], lc_empty);
        } else {
            verify(l_emptyList[2] !== lc_empty);
            compare(l_emptyList[2].status, lc_empty.status);
            compare(l_emptyList[2].location.toString(), lc_empty.location.toString());
        }

        // Non-const copy assingment operator with equality/inequality tests

        // Copy assignment with brace instantiation
        m_var = ({
                status: data.status,
                location: data.location,
                id: data.id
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

    name: "tst_add_file_t"
}
