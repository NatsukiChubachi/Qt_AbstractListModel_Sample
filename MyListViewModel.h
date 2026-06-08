/**
 * @file MyListViewModel.h
 * @brief QAbstractListModel継承のリストビュー用Model
 */
#ifndef MYLISTVIEWMODEL_H
#define MYLISTVIEWMODEL_H

// インクルード各種
#include <QAbstractListModel>
#include <QtQml>
#include <QString>
#include <QVector>

/**
 * @brief QAbstractListModel継承のリストビュー用Model
 */
class MyListViewModel : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT

public:

    /**
     * @brief リストビュー構造体
     */
    struct ListViewItem {
        QString title;
        bool    done;
    };

    /**
     * @brief 上記このListViewModelで使用する項目のインデックス定義
     * @note 上記構造体の上から順の項目と対応している
     */
    enum RoleListViewItem {
        RoleTitle = Qt::UserRole +1,        // (1) title
        RoleDone,                           // (2) done
    };


public:
    /**
     * @brief コンストラクタ
     * @param parent
     */
    explicit MyListViewModel( QObject* parent = nullptr );


    // QAbstractListModel継承により実装が必要な関数
    // これらのoverride関数はQML側の表示処理にも影響するため注意

    /**
     * @brief アイテム項目数の取得
     * @param parent
     * @return アイテム項目数
     */
    int rowCount( const QModelIndex& parent = QModelIndex() ) const override;

    /**
     * @brief アイテム項目データの取得
     * @param index
     * @param role
     * @return アイテムデータ
     */
    QVariant data( const QModelIndex& index, int role ) const override;

    /**
     * @brief 項目名の取得
     * @return 項目名情報
     */
    QHash<int, QByteArray> roleNames() const override;

    /**
     * @brief アイテムの追加を行う関数
     * @param title 追加するアイテムのタイトル名
     */
    Q_INVOKABLE void addItem( const QString& title );


private:
    /**
     * @brief メンバ変数
     */
    QVector<ListViewItem> _items;


};

#endif // MYLISTVIEWMODEL_H
