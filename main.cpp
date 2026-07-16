
#include <QApplication>
#include <QTranslator>
#include <QDebug>
#include <QFile>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlError>
#include <QtSql/QSqlQuery>

namespace 
{
	bool ensureRouteColumn(QSqlDatabase& db, const QString& columnName)
	{
		QSqlQuery query(db);
		if (!query.exec("PRAGMA table_info(route)"))
		{
			qDebug() << "Read route schema failed:" << query.lastError().text();
			return false;
		}

		while (query.next())
		{
			if (query.value(1).toString() == columnName)
			{
				return true;
			}
		}

		QSqlQuery alter(db);
		const QString sql = QString("ALTER TABLE route ADD COLUMN %1 INTEGER DEFAULT 0")
			.arg(columnName);
		if (!alter.exec(sql))
		{
			qDebug() << "Migrate route schema failed:" << sql << alter.lastError().text();
			return false;
		}

		qDebug() << "Added missing route column:" << columnName;
		return true;
	}



	bool ensureDatabaseSchema(QSqlDatabase& db)
	{
		return ensureRouteColumn(db, "ClockStyle")
			&& ensureRouteColumn(db, "TimeLeadValue");
	}
}//end namespace StaticValue

int main(int argc, char* argv[])
{
	QApplication a(argc, argv);
	QApplication::addLibraryPath("./plugins");  // 方法用于为应用程序动态加载库时添加搜索路径。这通常用于指定插件或动态链接库（DLL）的存放目录。
	QTranslator oTranslator;
	const bool translatorLoaded = oTranslator.load(":/qt_zh_CN");
	Q_UNUSED(translatorLoaded);
	a.installTranslator(&oTranslator);
	a.setQuitOnLastWindowClosed(false);

	QString qssPath = QCoreApplication::applicationDirPath() + QObject::tr("/dark.qss");
	QFile qssFile(qssPath);
	QString qss;
	if (qssFile.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		qss = QString::fromUtf8(qssFile.readAll());
		qssFile.close();
	}
	if (qss.isEmpty())
	{
		qss = QObject::tr(
			"QWidget { background-color: #1e1e1e; color: #dcdcdc; }"
			"QDialog, QMainWindow { background-color: #1e1e1e; color: #dcdcdc; }"
			"QMenuBar, QMenu { background-color: #252526; color: #dcdcdc; }"
			"QMenu::item:selected { background-color: #3a3d41; }"
			"QPushButton { background-color: #3a3d41; border: 1px solid #555555; padding: 4px 8px; }"
			"QPushButton:hover { background-color: #444444; }"
			"QLineEdit, QTextEdit, QPlainTextEdit, QComboBox, QSpinBox, QDoubleSpinBox {"
			"background-color: #252526; border: 1px solid #555555; color: #dcdcdc; }"
			"QTreeView, QListView, QTableView { background-color: #1e1e1e; color: #dcdcdc; }"
			"QHeaderView::section { background-color: #2d2d30; color: #dcdcdc; border: 1px solid #3a3d41; }"
			"QGraphicsView { background-color: #eef2f7; color: #111827; border: 1px solid #3a3d41; }"
			"QTreeView#leftTreeView { background-color: #f5f5f5; color: #000000; selection-background-color: #cce8ff; selection-color: #000000; }"
			"QTreeView#leftTreeView::item { padding: 4px 6px; }"
		);

	}

	if (!qss.isEmpty())
	{
		a.setStyleSheet(qss);
	}

	QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");//连接数据库引擎
	db.setDatabaseName("water.db"); //设置数据库名称
	db.setConnectOptions(); //设置连接选项
	//
	if (!db.open())
	{
		qDebug() << "Open DataBase false!" << db.lastError().text();
		db.close();
		return 0;
	}
	qDebug() << "open sqlite DB success!";

	if (!ensureDatabaseSchema(db)) // 确保数据库模式迁移成功
	{
		qDebug() << "Database schema migration failed.";
		db.close();
		return 0;
	}


	//读取数据库
	//StaticValue::GetInstance()->Parse();


	//MainWindow w;
	//w.show();
	//1 软件启动 发送到启动状态到web服务器

	return a.exec();

//	qDebug() << "Qt version: " << QT_VERSION_STR;

}