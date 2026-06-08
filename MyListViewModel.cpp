/**
 * @file MyListViewModel.h
 * @brief QAbstractListModel継承のリストビュー用Model
 */

// インクルード各種
#include "MyListViewModel.h"


/**
 * @brief コンストラクタ
 * @param parent
 */
MyListViewModel::MyListViewModel( QObject* parent )
    : QAbstractListModel( parent )
{

    // 初期項目の作成
    this->_items.append( { "todo1", false } );
    this->_items.append( { "todo2", true } );
    this->_items.append( { "todo3", false } );
}

/**
 * @brief アイテム項目数の取得
 * @param parent
 * @return アイテム項目数
 */
int MyListViewModel::rowCount( const QModelIndex& parent ) const
{

    // 引数パラメータparentは使用しない。警告に出ないようQ_UNUSEDを使用する
    Q_UNUSED( parent );

    // 現在アイテムリストの項目数を返す
    return this->_items.count();
}

/**
 * @brief アイテム項目データの取得
 * @param index
 * @param role
 * @return アイテムデータ
 */
QVariant MyListViewModel::data( const QModelIndex& index, int role ) const
{
    // 無効なIndexのときは空データを返す
    if ( !index.isValid() ) {
        return QVariant();
    }

    // indexの位置のアイテム情報を取得する
    const ListViewItem& item = this->_items[ index.row() ];

    switch( role ) {
    case RoleTitle:
        // titleの値を返す
        return item.title;
        break;

    case RoleDone:
        // doneの値を返す
        return item.done;
        break;

    default:
        // 該当しないroleの場合は空データを返す
        return QVariant();
        break;
    }
}

/**
 * @brief 項目名の取得
 * @return 項目名情報
 */
QHash<int, QByteArray> MyListViewModel::roleNames() const
{
    // リストビュー項目とHash内キー値の対応を返す
    QHash<int, QByteArray> value( {
        { RoleTitle, "title" },
        { RoleDone, "done" }
    } );

    return value;
}


/**
 * @brief アイテムの追加を行う関数
 * @param title 追加するアイテムのタイトル名
 */
void MyListViewModel::addItem( const QString& title )
{
    // リストビュー項目追加時に行う
    // データ構造変更中にアクセスが発生しないようにするため
    beginInsertRows( QModelIndex(), this->_items.count(), this->_items.count() );

    // リストビュー項目の追加
    // titleは引数パラメータから、doneは常にfalseで追加する
    this->_items.append( { title, false } );

    // リストビュー項目追加が完了したことを示すために呼び出す
    endInsertRows();
}
