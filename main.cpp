#include <QApplication>
#include <QWidget>
#include <QPainter>
#include <QTimer>
#include <QKeyEvent>
#include <QRandomGenerator>
#include <QRadialGradient>
#include <QLinearGradient>
#include <QFont>

class SnakeGame : public QWidget {
public:
    SnakeGame(QWidget *parent = nullptr) : QWidget(parent) {
        setWindowTitle("贪吃蛇大作战");
        setFixedSize(500, 550);

        snake.append(QPoint(12, 12));
        snake.append(QPoint(11, 12));
        snake.append(QPoint(10, 12));

        snakeColor = QColor::fromHsv(QRandomGenerator::global()->bounded(360), 200, 255);
        spawnFood();

        timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, &SnakeGame::updateGame);
        timer->start(120);
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        int cellSize = 20;
        int gameAreaHeight = 500;

        // 清新渐变背景
        QLinearGradient bgGradient(0, 0, 0, gameAreaHeight);
        bgGradient.setColorAt(0, QColor(200, 255, 220));
        bgGradient.setColorAt(1, QColor(180, 240, 255));
        painter.fillRect(0, 0, width(), gameAreaHeight, bgGradient);

        // 淡网格
        painter.setPen(QPen(QColor(255, 255, 255, 100), 1));
        for (int i = 0; i <= width() / cellSize; i++)
            painter.drawLine(i * cellSize, 0, i * cellSize, gameAreaHeight);
        for (int i = 0; i <= gameAreaHeight / cellSize; i++)
            painter.drawLine(0, i * cellSize, width(), i * cellSize);

        // 食物
        drawFood(painter, food.x() * cellSize + cellSize / 2, food.y() * cellSize + cellSize / 2, cellSize);

        // 蛇
        for (int i = snake.size() - 1; i >= 0; i--) {
            int x = snake[i].x() * cellSize + cellSize / 2;
            int y = snake[i].y() * cellSize + cellSize / 2;
            if (i == 0) drawSnakeHead(painter, x, y, cellSize);
            else drawSnakeBody(painter, x, y, cellSize * (0.85 + 0.15 * (1.0 - qreal(i) / snake.size())));
        }

        // 底部信息栏
        painter.fillRect(0, gameAreaHeight, width(), 50, QColor(255, 255, 255, 200));
        painter.setPen(QColor(80, 80, 80));
        QFont font("Microsoft YaHei", 14, QFont::Bold);
        painter.setFont(font);
        painter.drawText(20, gameAreaHeight + 32, QString("分数: %1").arg(score));
        painter.drawText(180, gameAreaHeight + 32, QString("最高: %1").arg(highScore));
        painter.drawText(350, gameAreaHeight + 32, "空格重开");
    }

    void keyPressEvent(QKeyEvent *event) override {
        switch (event->key()) {
            case Qt::Key_Up: case Qt::Key_W:
                if (direction != Down) nextDirection = Up; break;
            case Qt::Key_Down: case Qt::Key_S:
                if (direction != Up) nextDirection = Down; break;
            case Qt::Key_Left: case Qt::Key_A:
                if (direction != Right) nextDirection = Left; break;
            case Qt::Key_Right: case Qt::Key_D:
                if (direction != Left) nextDirection = Right; break;
            case Qt::Key_Space: resetGame(); break;
            case Qt::Key_P:
                paused = !paused;
                if (paused) timer->stop(); else timer->start(120);
                break;
        }
    }

private:
    enum Direction { Up, Down, Left, Right };
    QList<QPoint> snake;
    QPoint food;
    Direction direction = Right, nextDirection = Right;
    QTimer *timer;
    int score = 0, highScore = 0;
    bool paused = false, gameOverFlag = false;
    QColor snakeColor;

    void drawSnakeHead(QPainter &p, int x, int y, int size) {
        QRadialGradient g(x - 3, y - 3, size * 0.6);
        g.setColorAt(0, snakeColor.lighter(140));
        g.setColorAt(0.7, snakeColor);
        g.setColorAt(1, snakeColor.darker(120));
        p.setBrush(g); p.setPen(Qt::NoPen);
        p.drawEllipse(x - size/2 + 1, y - size/2 + 1, size - 2, size - 2);

        // 眼睛
        int eyeSize = size / 4, off = size / 4;
        int e1x = x, e1y = y, e2x = x, e2y = y;
        switch (direction) {
            case Right: e1x = x + off/2; e1y = y - off; e2x = x + off/2; e2y = y + off; break;
            case Left: e1x = x - off/2; e1y = y - off; e2x = x - off/2; e2y = y + off; break;
            case Up: e1x = x - off; e1y = y - off/2; e2x = x + off; e2y = y - off/2; break;
            case Down: e1x = x - off; e1y = y + off/2; e2x = x + off; e2y = y + off/2; break;
        }
        p.setBrush(QColor(255, 255, 255));
        p.drawEllipse(e1x - eyeSize/2, e1y - eyeSize/2, eyeSize, eyeSize);
        p.drawEllipse(e2x - eyeSize/2, e2y - eyeSize/2, eyeSize, eyeSize);
        p.setBrush(QColor(30, 30, 30));
        p.drawEllipse(e1x - eyeSize/4, e1y - eyeSize/4, eyeSize/2, eyeSize/2);
        p.drawEllipse(e2x - eyeSize/4, e2y - eyeSize/4, eyeSize/2, eyeSize/2);
    }

    void drawSnakeBody(QPainter &p, int x, int y, qreal size) {
        QRadialGradient g(x - 2, y - 2, size * 0.5);
        g.setColorAt(0, snakeColor.lighter(120));
        g.setColorAt(0.8, snakeColor);
        g.setColorAt(1, snakeColor.darker(110));
        p.setBrush(g); p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(x, y), size/2 - 1, size/2 - 1);
    }

    void drawFood(QPainter &p, int x, int y, int size) {
        QRadialGradient g(x - 3, y - 3, size * 0.6);
        g.setColorAt(0, QColor(255, 150, 150));
        g.setColorAt(0.5, QColor(255, 80, 80));
        g.setColorAt(1, QColor(200, 50, 50));
        p.setBrush(g); p.setPen(Qt::NoPen);
        p.drawEllipse(x - size/2 + 2, y - size/2 + 2, size - 4, size - 4);
        p.setBrush(QColor(255, 255, 255, 150));
        p.drawEllipse(x - size/4, y - size/3, size/4, size/5);
    }

    void updateGame() {
        if (paused || gameOverFlag) return;
        direction = nextDirection;
        QPoint head = snake.first();
        switch (direction) {
            case Up: head.ry()--; break; case Down: head.ry()++; break;
            case Left: head.rx()--; break; case Right: head.rx()++; break;
        }
        int cols = width() / 20, rows = 500 / 20;
        if (head.x() < 0 || head.x() >= cols || head.y() < 0 || head.y() >= rows || snake.contains(head)) {
            doGameOver(); return;
        }
        snake.prepend(head);
        if (head == food) { score += 10; if (score > highScore) highScore = score; spawnFood(); }
        else snake.removeLast();
        update();
    }

    void doGameOver() {
        gameOverFlag = true;
        update();
        QPainter p(this); p.setRenderHint(QPainter::Antialiasing);
        p.fillRect(0, 0, width(), 500, QColor(0, 0, 0, 100));
        QFont f("Microsoft YaHei", 28, QFont::Bold); p.setFont(f); p.setPen(Qt::white);
        p.drawText(rect().adjusted(0, 150, 0, 0), Qt::AlignHCenter, "游戏结束");
        f.setPointSize(18); p.setFont(f);
        p.drawText(rect().adjusted(0, 200, 0, 0), Qt::AlignHCenter, QString("得分: %1").arg(score));
        f.setPointSize(14); p.setFont(f);
        p.drawText(rect().adjusted(0, 260, 0, 0), Qt::AlignHCenter, "按空格键重新开始");
    }

    void spawnFood() {
        int cols = width() / 20, rows = 500 / 20;
        do { food.setX(QRandomGenerator::global()->bounded(cols)); food.setY(QRandomGenerator::global()->bounded(rows)); }
        while (snake.contains(food));
    }

    void resetGame() {
        snake.clear();
        snake.append(QPoint(12, 12)); snake.append(QPoint(11, 12)); snake.append(QPoint(10, 12));
        direction = Right; nextDirection = Right; score = 0; paused = false; gameOverFlag = false;
        snakeColor = QColor::fromHsv(QRandomGenerator::global()->bounded(360), 200, 255);
        spawnFood(); update();
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    SnakeGame game;
    game.show();
    return app.exec();
}
