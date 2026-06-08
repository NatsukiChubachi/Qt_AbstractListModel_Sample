import QtQuick
import QtQuick.Controls

Window {
    width:   640
    height:  480
    visible: true
    title:   qsTr("Qt_AbstractListModel_Sample")


    // リストビューに使用するModel
    MyListViewModel {

        id: _model;
    }


    // 画面デザイン
    Column {

        anchors.fill: parent
        spacing: 10
        padding: 10

        Row {

            // 追加項目のtitle名入力フィールド
            TextField {
                id: _inputField
                placeholderText: "New Task Name"
            }

            // 項目追加ボタン
            Button {

                text: "Add Task"
                enabled: ( _inputField.text === "" ) ? false : true

                background: Rectangle {
                    color:  parent.down ? "#2980b9" : "#3498db"
                    radius: 5
                }

                onClicked: {

                    // 項目追加を行い、入力フィールドをクリアする
                    _model.addItem( _inputField.text )
                    _inputField.text = ""
                }
            }
        }


        // リストビュー
        // MyListViewModelを使用してTodoリストのような表示を行う
        ListView {

            anchors.left:        parent.left
            anchors.right:       parent.right
            anchors.leftMargin:  20
            anchors.rightMargin: 20
            height: 400

            // MyListViewModelのidを指定して表示データにセットする
            model: _model

            delegate: Rectangle {

                width: parent.width
                height: 30
                border.width: 1

                Row {

                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 10

                    // スペース
                    Item {
                        width: 15
                        height: 10
                    }

                    // リストビュー項目のdoneの値をチェックボックスで表示する
                    // Q_PROPERTYとバインディングされているような状態のため
                    // チェックの動作で_model内のデータも変更されます。
                    CheckBox {

                        checked: done
                    }

                    // リストビュー項目のtitleの値を項目名として表示する
                    Text {

                        text: title
                    }
                }
            }
        }
    }

}
