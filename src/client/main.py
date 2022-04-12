# 这是一个示例 Python 脚本。

# 按 Shift+F10 执行或将其替换为您的代码。
# 按 按两次 Shift 在所有地方搜索类、文件、工具窗口、操作和设置。

import sys
from PyQt5.QtWidgets import QApplication, QMainWindow
from PyQt5 import QtCore, QtWidgets
import PyUI.login as EIMLogin
import PyUI.register as EIMRegister


def print_hi(name):
    # 在下面的代码行中使用断点来调试脚本。
    print(f'Hi, {name}')  # 按 Ctrl+F8 切换断点。


class UILogin(QtWidgets.QMainWindow, EIMLogin.Ui_WinLogin):
    def __init__(self):
        super(UILogin, self).__init__()
        self.setupUi(self)


class UIRegister(QtWidgets.QWidget, EIMRegister.Ui_WinRegister):
    def __init__(self):
        super(UIRegister, self).__init__()
        self.setupUi(self)

    # def closeEvent(self, event):
    #     reply = QtWidgets.QMessageBox.question(self, u'退出页面', u'是否确认退出页面?',
    #                                            QtWidgets.QMessageBox.Yes, QtWidgets.QMessageBox.No)
    #     if reply == QtWidgets.QMessageBox.Yes:
    #         event.accept()
    #     else:
    #         event.ignore();


class UIMgr:

    def login_btn_register_click(self):
        self.oWinLogin.close()
        self.oWinRegister.show()

    def register_btn_backlogin_click(self):
        self.oWinRegister.close()
        self.oWinLogin.show()

    def init_win_login(self):
        self.oWinLogin.BtnRegister.clicked.connect(self.login_btn_register_click)  # 初始化登录页面的注册按钮

    def init_win_register(self):
        self.oWinRegister.BtnBackLogin.clicked.connect(self.register_btn_backlogin_click)  # 初始化注册页面的返回按钮

    def __init__(self):
        self.oWinLogin = UILogin()
        self.oWinRegister = UIRegister()

        #初始化各页面
        self.init_win_login() #登录页面
        self.init_win_register() #注册页面

    def start(self):
        self.oWinLogin.show()


# 按间距中的绿色按钮以运行脚本。
if __name__ == '__main__':
    app = QtWidgets.QApplication(sys.argv)

    oUIMgr = UIMgr()
    oUIMgr.start()

    sys.exit(app.exec_())

# 访问 https://www.jetbrains.com/help/pycharm/ 获取 PyCharm 帮助
