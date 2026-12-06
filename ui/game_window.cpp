#include "game_window.hpp"

// 0 = normal
// 1 = show AI simulation (Debug)
int render_mode = 0;

Input *activeInput = nullptr;

NotificationQueue notifications;

PopupWindowLayer popuplayer;

GameMenu gameMenu({380, 800 - 40}, "sample");
ScoreResult lastFinalScore;

void GameWindow::run() {
    std::filesystem::create_directories("saves");

    sf::RenderWindow window(
        sf::VideoMode({windowWidth, windowHeight}),
        "NoGoNoLife",
        sf::Style::Titlebar | sf::Style::Close,
        sf::State::Windowed,
        sf::ContextSettings{0, 8}
    );
    window.setFramerateLimit(60);


    // define defaut texture
    texture::Stone::loadTexture(0);
    texture::Background::loadTexture(0);

    // define defaut audio
    audio::loadSound(0);
    audio::Music::setVolume(0.5);
    audio::SFX::setVolume(0.5);


    gameMenu.size = {380, windowHeight - boardMargin};
    gameMenu.setPosition({800, boardMargin / 2});
    gameMenu.setFillColor(sf::Color(220, 179, 92));

    while (window.isOpen()) {
        if (AIMoveEvent()) {
            audio::SFX::placeStone();
        }

        processEvents(window);

        if (mainGame.gameend && !hasShownScore) {
            lastFinalScore = mainGame.calculateScore(6.5);
            std::string winnerText = (lastFinalScore.winner == 1)
                ? "BLACK WINS!"
                : (lastFinalScore.winner == 2 ? "WHITE WINS!" : "DRAW!");

            std::ostringstream oss;
            oss << winnerText << "  B: " << std::fixed << std::setprecision(1)
                << lastFinalScore.blackTotal << " - W: " << lastFinalScore.whiteTotal;

            notifications.requestNotification(oss.str());
            CONSOLE_LOG("Game End! Black: %.1f (Stones:%d, Terr:%d) | White: %.1f (Stones:%d, Terr:%d, Komi:%.1f)\n",
                lastFinalScore.blackTotal, lastFinalScore.blackStones, lastFinalScore.blackTerritory,
                lastFinalScore.whiteTotal, lastFinalScore.whiteStones, lastFinalScore.whiteTerritory, lastFinalScore.komi);
            hasShownScore = true;
        } else if (!mainGame.gameend) {
            hasShownScore = false; // reset nếu người chơi bấm Undo hoặc Load game khác
        }

        // window.clear(sf::Color(220, 179, 92));
        window.clear(sf::Color(0, 0, 0));
        sf::RectangleShape wallpaper({windowWidth, windowHeight});
        wallpaper.setTexture(&texture::Background::wallpaper);
        window.draw(wallpaper);

        drawBoard(window);
        
        gameMenu.drawMenu(window);
        popuplayer.drawPopupWindows(window);
        notifications.drawNotifications(window);

        window.display();
    }
}

float GameWindow::boardSpacing() const {
    return (windowHeight - 2.f * boardMargin) /
           static_cast<float>(BOARDSIZE - 1);
}

bool GameWindow::pixelToBoardPosition(
    sf::Vector2i pixel,
    int& boardX,
    int& boardY
) const {
    const float spacing = boardSpacing();

    const int column = static_cast<int>(
        std::lround((static_cast<float>(pixel.x) - boardMargin) / spacing)
    );
    const int row = static_cast<int>(
        std::lround((static_cast<float>(pixel.y) - boardMargin) / spacing)
    );

    if (column < 0 || column >= BOARDSIZE ||
        row < 0 || row >= BOARDSIZE) {
        return false;
    }

    const float intersectionX = boardMargin + column * spacing;
    const float intersectionY = boardMargin + row * spacing;
    const float clickTolerance = spacing * 0.35f;

    if (std::abs(static_cast<float>(pixel.x) - intersectionX) > clickTolerance ||
        std::abs(static_cast<float>(pixel.y) - intersectionY) > clickTolerance) {
        return false;
    }

    boardX = column + 1;
    boardY = row + 1;

    return true;
}

// this look very bad, gotta change somehow
bool isSomethingHovered; // only check for this if the condition is not a hoverHandler
void GameWindow::MouseMoveEventHandler(sf::Event::MouseMoved *mouseButtonEvent) {
    //std::cout << "new mouse x: " << mouseButtonEvent->position.x << std::endl;
    //std::cout << "new mouse y: " << mouseButtonEvent->position.y << std::endl;

    isSomethingHovered = false;

    if (popuplayer.hoverHandler(mouseButtonEvent)) return;

    if ((!isSomethingHovered) && pixelToBoardPosition(mouseButtonEvent->position, stoneHoverX, stoneHoverY)) {
    } else {
        stoneHoverX = 0;
        stoneHoverY = 0;
    }

    gameMenu.hoverHandler(mouseButtonEvent);
}

void GameWindow::MouseScrollEventHandler(sf::Event::MouseWheelScrolled *mouseButtonEvent) {
    if (mouseButtonEvent->wheel == sf::Mouse::Wheel::Vertical) {
        if (popuplayer.scrollHandler(mouseButtonEvent)) return;
        // if (gameMenu.scrollHandler(mouseButtonEvent)) return;
    }
}

void GameWindow::MouseButtonPressedEventHandler(sf::Event::MouseButtonPressed *mouseButtonEvent) {
    if (mouseButtonEvent->button == sf::Mouse::Button::Left) {
        if (popuplayer.pressedHandler(mouseButtonEvent)) return;
        if (gameMenu.pressedHandler(mouseButtonEvent)) return;
    }
}

void GameWindow::MouseButtonReleasedEventHandler(sf::Event::MouseButtonReleased *mouseButtonEvent) {
    if (mouseButtonEvent->button == sf::Mouse::Button::Left) {
        if (popuplayer.releasedHandler(mouseButtonEvent)) return;
        if (gameMenu.releasedHandler(mouseButtonEvent)) return;

        int boardX = 0, boardY = 0;

        if (pixelToBoardPosition(mouseButtonEvent->position, boardX, boardY)) {
            // if (placeStone(boardX, boardY, games.back().turn)) {
            // }

            if (boardX != 0 && boardY != 0) {
                if (stonePlaceEvent(boardX, boardY)) {
                    audio::SFX::placeStone();
                }
            }
        }
        CONSOLE_LOG("clicked %d and %d\n", boardX, boardY);
    }
}

void GameWindow::processEvents(sf::RenderWindow& window) {
    while (std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }


        if(auto* textEnteredEvent = event->getIf<sf::Event::TextEntered>()){
            CONSOLE_LOG("TYPED %s and active %d", std::to_string(textEnteredEvent->unicode).c_str(), (int) (activeInput != nullptr));
            if (activeInput != nullptr) {
                activeInput->characterInput(textEnteredEvent->unicode);
            }
        }
        
        if (auto* mouseButtonEvent = event->getIf<sf::Event::MouseMoved>()) {
            MouseMoveEventHandler(mouseButtonEvent);
        }
        if (auto* mouseButtonEvent = event->getIf<sf::Event::MouseWheelScrolled>()) {
            MouseScrollEventHandler(mouseButtonEvent);
        }
        if (auto* mouseButtonEvent = event->getIf<sf::Event::MouseButtonPressed>()) {
            MouseButtonPressedEventHandler(mouseButtonEvent);
        }
        if (auto* mouseButtonEvent = event->getIf<sf::Event::MouseButtonReleased>()) {
            activeInput = nullptr;
            MouseButtonReleasedEventHandler(mouseButtonEvent);
        }
    }
}

void GameWindow::drawStone(sf::RenderWindow& window, int x, int y, bool side, bool isGhost, float radius) {
    const float spacing = boardSpacing();
    const float pixelX = boardMargin + (x - 1) * spacing + 0.2 * ((((x * y + 67) * 131) % 24) - 24 / 2);
    const float pixelY = boardMargin + (y - 1) * spacing + 0.2 * ((((y * x + 131) * 67) % 24) - 24 / 2);
    sf::CircleShape stone(radius);
    stone.setOrigin({radius, radius});
    stone.setPosition({pixelX, pixelY});
    // stone.setFillColor(sf::Color(1, 1, 1));
    if (isGhost) {
        if (side) stone.setFillColor(sf::Color(255, 255, 255, 120));
        else stone.setFillColor(sf::Color(0, 0, 0, 120));
    } else {
        if (side) {
            stone.setTexture(&texture::Stone::white);
        } else {
            stone.setTexture(&texture::Stone::black);
        }
    }
    window.draw(stone);
}

void GameWindow::drawBoard(sf::RenderWindow& window) {
    const float spacing = boardSpacing();

    sf::RectangleShape backboard(
        {windowHeight - boardMargin, windowHeight - boardMargin}
    );
    backboard.setPosition({boardMargin / 2, boardMargin / 2});
    backboard.setTexture(&texture::Background::board);
    window.draw(backboard);

    for (int i = 0; i < BOARDSIZE; ++i) {
        const float offset = boardMargin + static_cast<float>(i) * spacing;

        sf::RectangleShape horizontal(
            {windowHeight - 2.f * boardMargin, 1.f}
        );
        horizontal.setPosition({boardMargin, offset});
        horizontal.setFillColor(sf::Color::White);
        window.draw(horizontal);

        sf::RectangleShape vertical(
            {1.f, windowHeight - 2.f * boardMargin}
        );
        vertical.setPosition({offset, boardMargin});
        vertical.setFillColor(sf::Color::White);
        window.draw(vertical);
    }

    if (BOARDSIZE == 19) {
        constexpr int starCoords[3] = {3, 9, 15};
        const float starRadius = 4.5f;

        sf::CircleShape starPoint(starRadius);
        starPoint.setOrigin({starRadius, starRadius});
        starPoint.setFillColor(sf::Color(25, 25, 25, 240));
        starPoint.setOutlineThickness(1.5f);
        starPoint.setOutlineColor(sf::Color(255, 255, 255, 220));

        for (int col : starCoords) {
            for (int row : starCoords) {
                const float pixelX = boardMargin + static_cast<float>(col) * spacing + 0.5f;
                const float pixelY = boardMargin + static_cast<float>(row) * spacing + 0.5f;
                starPoint.setPosition({pixelX, pixelY});
                window.draw(starPoint);
            }
        }
    }

    for (int i = 1; i < BOARDSIZE + 1; ++i) {
        for (int j = 1; j < BOARDSIZE + 1; ++j) {
            const float radius = spacing * 0.45f;
            const float pixelX = boardMargin + (i - 1) * spacing;
            const float pixelY = boardMargin + (j - 1) * spacing;

            if (mainGame.currentBoard[i][j] == 1) {
                drawStone(window, i, j, 0, false);
            } else if (mainGame.currentBoard[i][j] == 2) {
                drawStone(window, i, j, 1, false);
            }
        }
    }

    //draw the last move marker
    if (!mainGame.previous_moves.empty()) {
        const Move& lastMove = mainGame.previous_moves.back();
        const int x = lastMove.position.x;
        const int y = lastMove.position.y;

        if (x > 0 && y > 0 && mainGame.currentBoard[x][y] != 0) {
            const float pixelX = boardMargin + (x - 1) * spacing + 0.2f * ((((x * y + 67) * 131) % 24) - 24 / 2);
            const float pixelY = boardMargin + (y - 1) * spacing + 0.2f * ((((y * x + 131) * 67) % 24) - 24 / 2);
            const float stoneRadius = spacing * 0.45f;

            sf::CircleShape lastMoveMarker(stoneRadius);
            lastMoveMarker.setOrigin({stoneRadius, stoneRadius});
            lastMoveMarker.setPosition({pixelX, pixelY});
            lastMoveMarker.setFillColor(sf::Color::Transparent);
            lastMoveMarker.setOutlineThickness(-2.5f);
            lastMoveMarker.setOutlineColor(sf::Color(255, 95, 75, 235));
            window.draw(lastMoveMarker);
        }
    }
    
    // draw territory markers when game ends
    if (mainGame.gameend) {
        const float markerSize = spacing * 0.28f;
        sf::RectangleShape marker({markerSize, markerSize});
        marker.setOrigin({markerSize / 2.f, markerSize / 2.f});
        marker.setOutlineThickness(1.f);
        for (int i = 1; i <= BOARDSIZE; ++i) {
            for (int j = 1; j <= BOARDSIZE; ++j) {
                int owner = lastFinalScore.territoryOwner[i][j];
                if (owner == 1 || owner == 2) {
                    const float pixelX = boardMargin + (i - 1) * spacing;
                    const float pixelY = boardMargin + (j - 1) * spacing;
                    marker.setPosition({pixelX, pixelY});
                    if (owner == 1) {
                        marker.setFillColor(sf::Color(20, 20, 20, 200));
                        marker.setOutlineColor(sf::Color(255, 255, 255, 180));
                    } else {
                        marker.setFillColor(sf::Color(245, 245, 245, 220));
                        marker.setOutlineColor(sf::Color(20, 20, 20, 180));
                    }
                    window.draw(marker);
                }
            }
        }
    }

    // draw the hover
    if (!mainGame.gameend && stoneHoverX != 0 && stoneHoverY != 0) {
        bool color = !mainGame.previous_moves.back().owner;
        drawStone(window, stoneHoverX, stoneHoverY, color, true);
    }
}


void NotificationQueue::requestNotification(std::string notification) {
    audio::SFX::newNotification();
    queue.push_front({notification, std::chrono::steady_clock::now()});
}

void NotificationQueue::drawNotifications(sf::RenderWindow& window) {
    auto currentTimeStamp = std::chrono::steady_clock::now();
    while ((!queue.empty()) && std::chrono::duration_cast<std::chrono::milliseconds>(currentTimeStamp - queue.back().second).count() > timeout) {
        queue.pop_back();
    }
    for (int i = 0; i < queue.size(); i++) {
        sf::RectangleShape notificationBackground(
            {size.x, size.y}
        );
        notificationBackground.setPosition({position.x, position.y + i * (size.y + margin)});
        notificationBackground.setFillColor(fillColor);
        window.draw(notificationBackground);

        sf::Text text(font.zpix);
        text.setString(queue[i].first);
        text.setCharacterSize(fontSize);
        sf::FloatRect textBoundingBox = text.getGlobalBounds();
        text.setPosition({position.x + margin, position.y + i * (size.y + margin) + (size.y - fontSize) / 2});
        text.setFillColor(color);
        text.setStyle(sf::Text::Regular);
        window.draw(text);
    }
}



void Button::setPosition(sf::Vector2f pos) {
    position = pos;
}

void Button::setFillColor(sf::Color clr) {
    fillColor = clr;
}
void Button::setHoverFillColor(sf::Color clr) {
    hoverFillColor = clr;
}
void Button::setColor(sf::Color clr) {
    color = clr;
}
void Button::setFontSize(float sz) {
    fontSize = sz;
}

void Button::drawButton(sf::RenderWindow& window) {
    sf::RectangleShape button(
        {size.x, size.y}
    );
    button.setPosition({position.x, position.y});
    if (hovered) button.setFillColor(hoverFillColor); else button.setFillColor(fillColor);
    window.draw(button);
    boundingBox = button.getGlobalBounds();

    sf::Text text(font.zpix);
    text.setString(sf::String::fromUtf8(innerText.begin(), innerText.end()));
    text.setCharacterSize(fontSize);
    sf::FloatRect textBoundingBox = text.getGlobalBounds();
    text.setPosition({position.x + (size.x - textBoundingBox.size.x) / 2, position.y + (size.y - fontSize) / 2});
    text.setFillColor(color);
    text.setStyle(sf::Text::Regular);
    window.draw(text);
}

bool Button::hoverHandler(sf::Event::MouseMoved *mouseButtonEvent) { 
    if ((!isSomethingHovered) && boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        hovered = true;
        isSomethingHovered = true;
    } else {
        hovered = false;
    }
    return false;
}

bool Button::pressedHandler(sf::Event::MouseButtonPressed *mouseButtonEvent) {   
    if (boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        CONSOLE_LOG("BUTTON BPRESSEDDDD");
        audio::SFX::pressButton();
        return true;
    }
    return false;
}

bool Button::releasedHandler(sf::Event::MouseButtonReleased *mouseButtonEvent) {
    if (boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        if (onClick != nullptr) onClick();
        return true;
    }
    return false;
}




void Slider::setPosition(sf::Vector2f pos) {
    position = pos;
}

void Slider::setFillColor(sf::Color clr) {
    fillColor = clr;
}
void Slider::setBackgroundFillColor(sf::Color clr) {
    backgroundFillColor = clr;
}
void Slider::setColor(sf::Color clr) {
    color = clr;
}
void Slider::setFontSize(float sz) {
    fontSize = sz;
}

void Slider::drawSlider(sf::RenderWindow& window) {
    sf::RectangleShape background(
        {size.x, size.y}
    );
    background.setPosition({position.x, position.y});
    background.setFillColor(backgroundFillColor);
    window.draw(background);
    boundingBox = background.getGlobalBounds();

    sf::RectangleShape active(
        {size.x * value, size.y}
    );
    active.setPosition({position.x, position.y});
    active.setFillColor(fillColor);
    window.draw(active);
}

bool Slider::hoverHandler(sf::Event::MouseMoved *mouseButtonEvent) { 
    if (hold) {
        audio::SFX::moveSlider();
        value = (mouseButtonEvent->position.x - position.x) / size.x;
        if (value < 0) value = 0;
        else if (value > 1) value = 1;

        if (onChange != nullptr) {
            onChange(value);
        }
    }
    if ((!isSomethingHovered) && boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        isSomethingHovered = true;
    } else {
    }
    return false;
}

bool Slider::pressedHandler(sf::Event::MouseButtonPressed *mouseButtonEvent) {  
    if (boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        hold = true;
        return true;
    } 
    return false;
}

bool Slider::releasedHandler(sf::Event::MouseButtonReleased *mouseButtonEvent) {
    if (hold) {
        hold = false;
        return true;
    }
    if (boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        return true;
    }
    return false;
}



void Input::setPosition(sf::Vector2f pos) {
    position = pos;
}

void Input::setFillColor(sf::Color clr) {
    fillColor = clr;
}
void Input::setHoverFillColor(sf::Color clr) {
    hoverFillColor = clr;
}
void Input::setColor(sf::Color clr) {
    color = clr;
}
void Input::setFontSize(float sz) {
    fontSize = sz;
}

void Input::drawInput(sf::RenderWindow& window) {
    sf::RectangleShape button(
        {size.x, size.y}
    );
    button.setPosition({position.x, position.y});
    if (hovered || activeInput == this) button.setFillColor(hoverFillColor); else button.setFillColor(fillColor);
    window.draw(button);
    boundingBox = button.getGlobalBounds();

    sf::Text text(font.zpix);
    if (blickCycleState++ % (blinkCycle * 2) < blinkCycle && this == activeInput) text.setString(innerText + "_"); else text.setString(innerText);
    text.setCharacterSize(fontSize);
    text.setPosition({position.x + (size.y - fontSize), position.y + (size.y - fontSize) / 2});
    text.setFillColor(color);
    text.setStyle(sf::Text::Regular);
    window.draw(text);
}

bool Input::characterInput(char32_t unicode) {
    if (unicode != 8) {
        if (('a' <= unicode && unicode <= 'z') ||
            ('A' <= unicode && unicode <= 'Z') || 
            ('0' <= unicode && unicode <= '9') ||
            (unicode == '_' || unicode == '-')
        ) {
            activeInput->innerText.push_back(char(unicode));
            return true;
        }
    } else {
        if (!activeInput->innerText.empty()) {
            activeInput->innerText.pop_back();
            return true;
        }
    } 
    return false;
}

bool Input::hoverHandler(sf::Event::MouseMoved *mouseButtonEvent) { 
    if ((!isSomethingHovered) && boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        CONSOLE_LOG("HOVING ");
        hovered = true;
        isSomethingHovered = true;
    } else {
        hovered = false;
    }
    return false;
}

bool Input::pressedHandler(sf::Event::MouseButtonPressed *mouseButtonEvent) {   
    return false;
}

bool Input::releasedHandler(sf::Event::MouseButtonReleased *mouseButtonEvent) {
    if (boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        activeInput = this;
        if (onClick != nullptr) onClick();
        return true;
    }
    return false;
}


void DropdownSelector::addSelection(std::string str) {
    Button *selection = new Button(size, str);
    selectionList.push_back(selection); 

    selection->fontSize = fontSize;
    selection->position = {position.x, position.y + selectionList.size() * size.y};
    selection->fillColor = fillColor;
    selection->hoverFillColor = hoverFillColor;
    selection->color = color;
    selection->size = size;
}
void DropdownSelector::addSelectionList(std::vector<std::string> vtrstr) {

}

void DropdownSelector::setPosition(sf::Vector2f pos) {
    position = pos;
    activeSelection.position = position;
    for (int i = 0; i < selectionList.size(); i++) {
        Button * selection = selectionList[i];
        selection->position = {position.x, position.y + (i + 1) * size.y};
    }
}

void DropdownSelector::setFillColor(sf::Color clr) {
    fillColor = clr;
    activeSelection.setFillColor(clr);
    for (int i = 0; i < selectionList.size(); i++) {
        Button * selection = selectionList[i];
        selection->setFillColor(clr);
    }
}
void DropdownSelector::setHoverFillColor(sf::Color clr) {
    hoverFillColor = clr;
    activeSelection.setHoverFillColor(clr);
    for (int i = 0; i < selectionList.size(); i++) {
        Button * selection = selectionList[i];
        selection->setHoverFillColor(clr);
    }
}
void DropdownSelector::setColor(sf::Color clr) {
    color = clr;
    activeSelection.setColor(clr);
    for (int i = 0; i < selectionList.size(); i++) {
        Button * selection = selectionList[i];
        selection->setColor(clr);
    }
}
void DropdownSelector::setFontSize(float sz) {
    fontSize = sz;
    activeSelection.setFontSize(sz);
    for (int i = 0; i < selectionList.size(); i++) {
        Button * selection = selectionList[i];
        selection->setFontSize(sz);
    }
}

void DropdownSelector::drawDropdownSelector(sf::RenderWindow& window) {
    activeSelection.drawButton(window);
    if (droped) for (Button * selection : selectionList) {
        CONSOLE_LOG("pos : %d %d", selection->position.x, selection->position.y);
        selection->drawButton(window);
    }
}

bool DropdownSelector::hoverHandler(sf::Event::MouseMoved *mouseButtonEvent) { 
    if (activeSelection.hoverHandler(mouseButtonEvent)) {
    }
    if (droped) for (Button *selection : selectionList) {
        if (selection->hoverHandler(mouseButtonEvent)) {
        }
    }
    return false;
}

bool DropdownSelector::pressedHandler(sf::Event::MouseButtonPressed *mouseButtonEvent) {
    if (activeSelection.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (droped) for (int i = 0; i < selectionList.size(); i++) {
        if (selectionList[i]->pressedHandler(mouseButtonEvent)) {
            return true;
        }
    }   
    return false;
}

bool DropdownSelector::releasedHandler(sf::Event::MouseButtonReleased *mouseButtonEvent) {
    if (activeSelection.releasedHandler(mouseButtonEvent)) {
        CONSOLE_LOG("I CLIKEDDDD");
        droped = !droped;
        return true;
    }
    if (droped) for (int i = 0; i < selectionList.size(); i++) {
        if (selectionList[i]->releasedHandler(mouseButtonEvent)) {
            switchSelection(i);
            droped = false;
            return true;
        }
    }
    droped = false;
    return false;
}


void TurnIndicator::setPosition(sf::Vector2f pos) {
    position = pos;
}
void TurnIndicator::setFillColor(sf::Color clr) {
    fillColor = clr;
}
void TurnIndicator::setColor(sf::Color clr) {
    color = clr;
}

void TurnIndicator::drawIndicator(sf::RenderWindow& window) {
    sf::RectangleShape background(
        {size.x, size.y}
    );
    background.setPosition({position.x, position.y});
    background.setFillColor(fillColor);
    window.draw(background);
    boundingBox = background.getGlobalBounds();

    const float radius = 25.f;

    sf::CircleShape stone(radius);
    stone.setOrigin({radius, radius});
    stone.setPosition({position.x + size.y / 2, position.y + size.y / 2});
    if (mainGame.gameend) {
        if (lastFinalScore.winner == 1 || lastFinalScore.winner == 2) {
            stone.setTexture(lastFinalScore.winner == 2 ? &texture::Stone::white : &texture::Stone::black);
            window.draw(stone);
        }

        std::string winnerLabel = (lastFinalScore.winner == 1)
            ? "BLACK WINS!"
            : (lastFinalScore.winner == 2 ? "WHITE WINS!" : "DRAW!");

        std::ostringstream scoreLine;
        scoreLine << "B: " << std::fixed << std::setprecision(1)
                  << lastFinalScore.blackTotal << " - W: " << lastFinalScore.whiteTotal;

        sf::Text titleText(font.zpix);
        titleText.setString(winnerLabel);
        titleText.setCharacterSize(20);
        titleText.setPosition({position.x + 80, position.y + 10});
        titleText.setFillColor(color);
        titleText.setStyle(sf::Text::Regular);
        window.draw(titleText);

        sf::Text detailText(font.zpix);
        detailText.setString(scoreLine.str());
        detailText.setCharacterSize(16);
        detailText.setPosition({position.x + 80, position.y + 40});
        detailText.setFillColor(color);
        detailText.setStyle(sf::Text::Regular);
        window.draw(detailText);
        return;
    }

    bool side = !mainGame.previous_moves.back().owner;
    stone.setTexture(side ? &texture::Stone::white : &texture::Stone::black);
    window.draw(stone);

    if (mainGame.previous_moves.back().owner == 1) {
        innerText = "Black turn";
    } else {
        innerText = "White turn";
    }


    sf::Text text(font.zpix);
    text.setString(innerText);
    text.setCharacterSize(fontSize);
    sf::FloatRect textBoundingBox = text.getGlobalBounds();
    text.setPosition({position.x + 100, position.y + (size.y - fontSize) / 2});
    text.setFillColor(color);
    text.setStyle(sf::Text::Regular);
    window.draw(text);
}





void GameMenu::setPosition(sf::Vector2f pos) {
    position = pos;

    undoButton.setPosition({position.x + menuMargin, position.y + menuMargin});
    redoButton.setPosition({position.x + (size.x + menuMargin) / 2, position.y + menuMargin});
    passButton.setPosition({position.x + menuMargin, position.y + buttonHeight + 2 * menuMargin});

    gamemodeSelector.setPosition({position.x + menuMargin, 220});
    
    saveButton.setPosition({position.x + menuMargin, 310});
    loadButton.setPosition({position.x + (size.x + menuMargin) / 2, 310});
    configurationButton.setPosition({position.x + menuMargin, 390});

    indicator.setPosition({position.x + menuMargin, position.y + size.y - indicator.size.y - menuMargin});
}

void GameMenu::setFillColor(sf::Color clr) {
    color = clr;
}

void GameMenu::drawMenu(sf::RenderWindow& window) {
    sf::RectangleShape background(
        {size.x, size.y}
    );
    background.setPosition({position.x, position.y});
    background.setTexture(&texture::Background::sidebar);
    window.draw(background);

    undoButton.drawButton(window);
    redoButton.drawButton(window);
    passButton.drawButton(window);
    
    saveButton.drawButton(window);
    loadButton.drawButton(window);
    configurationButton.drawButton(window);

    gamemodeSelector.drawDropdownSelector(window);

    indicator.drawIndicator(window);
}

bool GameMenu::hoverHandler(sf::Event::MouseMoved *mouseButtonEvent) { 
    if (undoButton.hoverHandler(mouseButtonEvent)) {
    }
    if (redoButton.hoverHandler(mouseButtonEvent)) {
    }
    if (passButton.hoverHandler(mouseButtonEvent)) {
    }
    if (gamemodeSelector.hoverHandler(mouseButtonEvent)) {
    }
    if (saveButton.hoverHandler(mouseButtonEvent)) {
    }
    if (loadButton.hoverHandler(mouseButtonEvent)) {
    }
    if (configurationButton.hoverHandler(mouseButtonEvent)) {
    }
    return false;
}

bool GameMenu::pressedHandler(sf::Event::MouseButtonPressed *mouseButtonEvent) {  
    if (undoButton.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (redoButton.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (passButton.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (gamemodeSelector.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (saveButton.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (loadButton.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (configurationButton.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    return false;
}

bool GameMenu::releasedHandler(sf::Event::MouseButtonReleased *mouseButtonEvent) {
    if (undoButton.releasedHandler(mouseButtonEvent)) {
        return true;
    }
    if (redoButton.releasedHandler(mouseButtonEvent)) {
        return true;
    }
    if (passButton.releasedHandler(mouseButtonEvent)) {
        return true;
    }
    if (gamemodeSelector.releasedHandler(mouseButtonEvent)) {
        return true;
    }
    if (saveButton.releasedHandler(mouseButtonEvent)) {
        popuplayer.savepopup.turnVisible();
        return true;
    }
    if (loadButton.releasedHandler(mouseButtonEvent)) {
        popuplayer.loadpopup.turnVisible();
        return true;
    }
    if (configurationButton.releasedHandler(mouseButtonEvent)) {
        popuplayer.configpopup.turnVisible();
        return true;
    }
    return false;
}




void SavePopupWindow::drawWindow(sf::RenderWindow& window) {
    if (!visible) return;

    sf::RectangleShape background(
        {size.x, size.y}
    );
    background.setPosition({position.x, position.y}); boundingBox = background.getGlobalBounds();
    background.setTexture(&texture::Background::window);
    background.setTextureRect(sf::IntRect({0, 0}, {(int)size.x, (int)size.y}));
    window.draw(background);

    sf::RectangleShape titlebarBackground(
        {size.x, titlebarHeight}
    );
    titlebarBackground.setPosition({position.x, position.y});
    titlebarBackground.setFillColor(sf::Color(0, 0, 180));
    window.draw(titlebarBackground);

    sf::Text title(font.zpix);
    title.setString(titleString);
    title.setFillColor(inverseColor);
    title.setCharacterSize(titlebarHeight - borderWidth * 3);
    title.setPosition({position.x + borderWidth * 2, position.y + borderWidth});
    window.draw(title);

    closeButton.drawButton(window);

    textInput.drawInput(window);

    saveButton.drawButton(window);

    sf::RectangleShape border(
        {size.x, size.y}
    );
    border.setPosition({position.x, position.y});
    border.setOutlineColor(sf::Color(120, 120, 120));
    border.setOutlineThickness(-borderWidth);
    border.setFillColor(sf::Color(0, 0, 0, 0));
    window.draw(border);
}

bool SavePopupWindow::turnVisible() {
    visible = true;
    char path[] = ".\\saves";
    std::vector<std::string> namelist;
    if (!listFilesOnly(path, namelist)) return false;

    std::string defaultName;
    for (int i = 1; i < 69; i++) {
        defaultName = "save" + std::to_string(i);
        bool matched = false;
        for (std::string &filename : namelist) matched = matched || (defaultName + ".txt" == filename);
        if (!matched) break;
    }
    textInput.innerText = defaultName;

    return true;
}

bool SavePopupWindow::hoverHandler(sf::Event::MouseMoved *mouseButtonEvent) {
    if (!visible) return false;
    if (closeButton.hoverHandler(mouseButtonEvent)) {
    }
    if (textInput.hoverHandler(mouseButtonEvent)) {
    }
    if (saveButton.hoverHandler(mouseButtonEvent)) {
    }
    if ((!isSomethingHovered) && boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        isSomethingHovered = true;
    }
    return false;
}
bool SavePopupWindow::pressedHandler(sf::Event::MouseButtonPressed *mouseButtonEvent) {
    if (!visible) return false;
    if (closeButton.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (textInput.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (saveButton.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        return true;
    }
    return false;
}
bool SavePopupWindow::scrollHandler(sf::Event::MouseWheelScrolled *mouseButtonEvent) {
    return false;
}
bool SavePopupWindow::releasedHandler(sf::Event::MouseButtonReleased *mouseButtonEvent) {
    if (!visible) return false;
    if (closeButton.releasedHandler(mouseButtonEvent)) {
        visible = false;
        return true;
    }
    if (textInput.releasedHandler(mouseButtonEvent)) {
        return true;
    }
    if (saveButton.releasedHandler(mouseButtonEvent)) {
        char path[] = ".\\saves";
        std::vector<std::string> namelist;
        if (!listFilesOnly(path, namelist)) {
            notifications.requestNotification("Can't open save folder");
        } else {
            bool matched = false;
            for (std::string &filename : namelist) matched = matched || (textInput.innerText + ".txt" == filename);
            if (matched) {
                notifications.requestNotification("Name already existed");
            } else if (saveGame(textInput.innerText)) {
                visible = false;
                notifications.requestNotification("Game saved!");
            } else {
                notifications.requestNotification("Trouble saving game");
            }
        }
        return true;
    }
    if (boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        return true;
    } else {
        visible = false;
        return true;
    }
    return false;
}



void LoadPopupWindow::drawWindow(sf::RenderWindow& window) {
    if (!visible) return;

    sf::RectangleShape background(
        {size.x, size.y}
    );
    background.setPosition({position.x, position.y}); boundingBox = background.getGlobalBounds();
    background.setTexture(&texture::Background::window);
    background.setTextureRect(sf::IntRect({0, 0}, {(int)size.x, (int)size.y}));
    window.draw(background);

    sf::RectangleShape titlebarBackground(
        {size.x, titlebarHeight}
    );
    titlebarBackground.setPosition({position.x, position.y});
    titlebarBackground.setFillColor(sf::Color(0, 0, 180));
    window.draw(titlebarBackground);

    sf::Text title(font.zpix);
    title.setString(titleString);
    title.setFillColor(inverseColor);
    title.setCharacterSize(titlebarHeight - borderWidth * 3);
    title.setPosition({position.x + borderWidth * 2, position.y + borderWidth});
    window.draw(title);

    closeButton.drawButton(window);


    window.draw(namelistMask, sf::StencilMode{sf::StencilComparison::Always, sf::StencilUpdateOperation::Replace, 1, 0xff, true});

    for (int i = 0; i < namelist.size(); i++) {
        sf::RectangleShape background(
            {size.x - margin * 2, optionHeight}
        );
        background.setPosition({position.x + margin + scrollOffset.x, position.y + titlebarHeight + margin + i * optionHeight + scrollOffset.y}); 
        if (background.getGlobalBounds().contains(sf::Vector2f(cursorPosition.x, cursorPosition.y))) background.setFillColor(sf::Color(0, 0, 255));
        else background.setFillColor(sf::Color(0, 0, 200));

        background.setOutlineColor(sf::Color(120, 120, 120));
        background.setOutlineThickness(-borderWidth / 3);

        window.draw(background, sf::StencilMode{sf::StencilComparison::Equal, sf::StencilUpdateOperation::Keep, 1, 0xff, false});

        sf::Text filename(font.zpix);
        filename.setString(namelist[i]);
        filename.setFillColor(inverseColor);
        filename.setCharacterSize(optionHeight * (3.0/5));
        filename.setPosition({position.x + margin + scrollOffset.x + (optionHeight / 5), position.y + titlebarHeight + (optionHeight / 5) + margin + i * optionHeight + scrollOffset.y});
        window.draw(filename, sf::StencilMode{sf::StencilComparison::Equal, sf::StencilUpdateOperation::Keep, 1, 0xff, false});
    }

    window.draw(namelistMask, sf::StencilMode{sf::StencilComparison::Always, sf::StencilUpdateOperation::Replace, 0, 0xff, true});

    sf::RectangleShape border(
        {size.x, size.y}
    );
    border.setPosition({position.x, position.y});
    border.setOutlineColor(sf::Color(120, 120, 120));
    border.setOutlineThickness(-borderWidth);
    border.setFillColor(sf::Color(0, 0, 0, 0));
    window.draw(border);
}

bool LoadPopupWindow::turnVisible() {
    visible = true;
    char path[] = ".\\saves";
    namelist.clear();
    if (!listFilesOnly(path, namelist)) return false;
    for (std::string &filename : namelist) {
        filename.pop_back();
        filename.pop_back();
        filename.pop_back();
        filename.pop_back();
    }

    return true;
}

bool LoadPopupWindow::hoverHandler(sf::Event::MouseMoved *mouseButtonEvent) {
    if (!visible) return false;
    cursorPosition = mouseButtonEvent->position;
    if (closeButton.hoverHandler(mouseButtonEvent)) {
    }
    if ((!isSomethingHovered) && boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        isSomethingHovered = true;
    }
    return false;
}
bool LoadPopupWindow::scrollHandler(sf::Event::MouseWheelScrolled *mouseButtonEvent) {
    CONSOLE_LOG("scrolled %f", mouseButtonEvent->delta);
    if (boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        if (namelistMask.getGlobalBounds().contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
            scrollOffset.y += mouseButtonEvent->delta * scrollSpeed;
            if (scrollOffset.y > 0) scrollOffset.y = 0;
            if (scrollOffset.y < namelistMask.getSize().y - namelist.size() * optionHeight) scrollOffset.y = namelistMask.getSize().y - namelist.size() * optionHeight;
        }
        return true;
    }
    return false;
}
bool LoadPopupWindow::pressedHandler(sf::Event::MouseButtonPressed *mouseButtonEvent) {
    if (!visible) return false;
    if (closeButton.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        return true;
    }
    return false;
}
bool LoadPopupWindow::releasedHandler(sf::Event::MouseButtonReleased *mouseButtonEvent) {
    if (!visible) return false;
    if (closeButton.releasedHandler(mouseButtonEvent)) {
        visible = false;
        return true;
    }
    if (boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        if (namelistMask.getGlobalBounds().contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
            int index = floor((mouseButtonEvent->position.y - (position.y + titlebarHeight + margin + 0 * optionHeight + scrollOffset.y)) / optionHeight);
            if (loadGame(namelist[index])) {
                notifications.requestNotification("Game loaded");
                gameMenu.gamemodeSelector.switchSelection(gamemode_flag);
                visible = false;
            } else {
                notifications.requestNotification("Failed to load game");
            }
        }
        return true;
    } else {
        visible = false;
        return true;
    }
    return false;
}





void ConfigurationPopupWindow::drawWindow(sf::RenderWindow& window) {
    if (!visible) return;

    sf::RectangleShape background(
        {size.x, size.y}
    );
    background.setPosition({position.x, position.y}); boundingBox = background.getGlobalBounds();
    background.setTexture(&texture::Background::window);
    background.setTextureRect(sf::IntRect({0, 0}, {(int)size.x, (int)size.y}));
    window.draw(background);

    sf::RectangleShape titlebarBackground(
        {size.x, titlebarHeight}
    );
    titlebarBackground.setPosition({position.x, position.y});
    titlebarBackground.setFillColor(sf::Color(0, 0, 180));
    window.draw(titlebarBackground);

    sf::Text title(font.zpix);
    title.setString(titleString);
    title.setFillColor(inverseColor);
    title.setCharacterSize(titlebarHeight - borderWidth * 3);
    title.setPosition({position.x + borderWidth * 2, position.y + borderWidth});
    window.draw(title);

    closeButton.drawButton(window);

    musicSlider.drawSlider(window);
    sf::Text titleMusicSlider(font.zpix);
    titleMusicSlider.setString("Music volume");
    titleMusicSlider.setFillColor(color);
    titleMusicSlider.setCharacterSize(titlebarHeight - borderWidth * 3);
    titleMusicSlider.setPosition({musicSlider.position.x, musicSlider.position.y - 40});
    window.draw(titleMusicSlider);

    SFXSlider.drawSlider(window);
    sf::Text titleSFXSlider(font.zpix);
    titleSFXSlider.setString("SFX Volume");
    titleSFXSlider.setFillColor(color);
    titleSFXSlider.setCharacterSize(titlebarHeight - borderWidth * 3);
    titleSFXSlider.setPosition({SFXSlider.position.x, SFXSlider.position.y - 40});
    window.draw(titleSFXSlider);

    musicSelector.drawDropdownSelector(window);
    sf::Text titleMusicSelector(font.zpix);
    titleMusicSelector.setString("Songs");
    titleMusicSelector.setFillColor(color);
    titleMusicSelector.setCharacterSize(titlebarHeight - borderWidth * 3);
    titleMusicSelector.setPosition({musicSelector.position.x, musicSelector.position.y - 40});
    window.draw(titleMusicSelector);

    sfxSelector.drawDropdownSelector(window);
    sf::Text titleSFXSelector(font.zpix);
    titleSFXSelector.setString("SFX Themes");
    titleSFXSelector.setFillColor(color);
    titleSFXSelector.setCharacterSize(titlebarHeight - borderWidth * 3);
    titleSFXSelector.setPosition({sfxSelector.position.x, sfxSelector.position.y - 40});
    window.draw(titleSFXSelector);

    stoneTextureSelector.drawDropdownSelector(window);
    sf::Text titleStoneTextureSelector(font.zpix);
    titleStoneTextureSelector.setString("Stone textures");
    titleStoneTextureSelector.setFillColor(color);
    titleStoneTextureSelector.setCharacterSize(titlebarHeight - borderWidth * 3);
    titleStoneTextureSelector.setPosition({stoneTextureSelector.position.x, stoneTextureSelector.position.y - 40});
    window.draw(titleStoneTextureSelector);

    backgroundTextureSelector.drawDropdownSelector(window);
    sf::Text titleBackgroundTextureSelector(font.zpix);
    titleBackgroundTextureSelector.setString("Background textures");
    titleBackgroundTextureSelector.setFillColor(color);
    titleBackgroundTextureSelector.setCharacterSize(titlebarHeight - borderWidth * 3);
    titleBackgroundTextureSelector.setPosition({backgroundTextureSelector.position.x, backgroundTextureSelector.position.y - 40});
    window.draw(titleBackgroundTextureSelector);


    sf::RectangleShape border(
        {size.x, size.y}
    );
    border.setPosition({position.x, position.y});
    border.setOutlineColor(sf::Color(120, 120, 120));
    border.setOutlineThickness(-borderWidth);
    border.setFillColor(sf::Color(0, 0, 0, 0));
    window.draw(border);
}

bool ConfigurationPopupWindow::turnVisible() {
    visible = true;

    return true;
}

bool ConfigurationPopupWindow::hoverHandler(sf::Event::MouseMoved *mouseButtonEvent) {
    if (!visible) return false;
    cursorPosition = mouseButtonEvent->position;
    if (closeButton.hoverHandler(mouseButtonEvent)) {
    }
    if (stoneTextureSelector.hoverHandler(mouseButtonEvent)) {
    }
    if (backgroundTextureSelector.hoverHandler(mouseButtonEvent)) {
    }
    if (musicSelector.hoverHandler(mouseButtonEvent)) {
    }
    if (sfxSelector.hoverHandler(mouseButtonEvent)) {
    }
    if (musicSlider.hoverHandler(mouseButtonEvent)) {
    }
    if (SFXSlider.hoverHandler(mouseButtonEvent)) {
    }
    if ((!isSomethingHovered) && boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        isSomethingHovered = true;
    }
    return false;
}
bool ConfigurationPopupWindow::scrollHandler(sf::Event::MouseWheelScrolled *mouseButtonEvent) {
    if (boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        return true;
    }
    return false;
}
bool ConfigurationPopupWindow::pressedHandler(sf::Event::MouseButtonPressed *mouseButtonEvent) {
    if (!visible) return false;
    if (closeButton.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (stoneTextureSelector.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (backgroundTextureSelector.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (musicSelector.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (sfxSelector.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (musicSlider.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (SFXSlider.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        return true;
    }
    return false;
}
bool ConfigurationPopupWindow::releasedHandler(sf::Event::MouseButtonReleased *mouseButtonEvent) {
    if (!visible) return false;
    if (musicSlider.releasedHandler(mouseButtonEvent)) {
        // return true;
    }
    if (SFXSlider.releasedHandler(mouseButtonEvent)) {
        // return true;
    }
    if (closeButton.releasedHandler(mouseButtonEvent)) {
        visible = false;
        return true;
    }
    if (stoneTextureSelector.releasedHandler(mouseButtonEvent)) {
        return true;
    }
    if (backgroundTextureSelector.releasedHandler(mouseButtonEvent)) {
        return true;
    }
    if (musicSelector.releasedHandler(mouseButtonEvent)) {
        return true;
    }
    if (sfxSelector.releasedHandler(mouseButtonEvent)) {
        return true;
    }
    if (boundingBox.contains(sf::Vector2f(mouseButtonEvent->position.x, mouseButtonEvent->position.y))) {
        return true;
    } else {
        visible = false;
        return true;
    }
    return false;
}





void PopupWindowLayer::drawPopupWindows(sf::RenderWindow& window) {
    configpopup.drawWindow(window);
    loadpopup.drawWindow(window);
    savepopup.drawWindow(window);
}

bool PopupWindowLayer::hoverHandler(sf::Event::MouseMoved *mouseButtonEvent) {
    if (savepopup.hoverHandler(mouseButtonEvent)) {
    }
    if (loadpopup.hoverHandler(mouseButtonEvent)) {
    }
    if (configpopup.hoverHandler(mouseButtonEvent)) {
    }
    return false;
}
bool PopupWindowLayer::scrollHandler(sf::Event::MouseWheelScrolled *mouseButtonEvent) {
    if (savepopup.scrollHandler(mouseButtonEvent)) {
        return true;
    }
    if (loadpopup.scrollHandler(mouseButtonEvent)) {
        return true;
    }
    if (configpopup.scrollHandler(mouseButtonEvent)) {
        return true;
    }
    return false;
}
bool PopupWindowLayer::pressedHandler(sf::Event::MouseButtonPressed *mouseButtonEvent) {
    if (savepopup.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (loadpopup.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    if (configpopup.pressedHandler(mouseButtonEvent)) {
        return true;
    }
    return false;
}
bool PopupWindowLayer::releasedHandler(sf::Event::MouseButtonReleased *mouseButtonEvent) {
    if (savepopup.releasedHandler(mouseButtonEvent)) {
        return true;
    }
    if (loadpopup.releasedHandler(mouseButtonEvent)) {
        return true;
    }
    if (configpopup.releasedHandler(mouseButtonEvent)) {
        return true;
    }
    return false;
}