#include "core/App.h"
#include "UI/components/Admin/FontManager.h"
#include "utils/FileUtils.h"
#include <SFML/Graphics.hpp>

using namespace sf;

static sf::ContextSettings makeWindowSettings() {
    sf::ContextSettings s;
    s.antiAliasingLevel = 8;
    return s;
}

App::App()
    : window(VideoMode({1728, 972}), L"PBL2 - XÂY DỰNG HỆ THỐNG QUẢN LÝ RẠP CHIẾU PHIM KẾT HỢP THỐNG KÊ DOANH THU", Style::Titlebar | Style::Close, State::Windowed, makeWindowSettings()),
      state(AppState::LOGIN),
      previousState(AppState::LOGIN)
{
    window.setFramerateLimit(60);

    FontManager::instance().init();
    font = FontManager::instance().regular();

    if (!detail_font.openFromFile(FileUtils::resolveDataPath("assets/fonts/quicksand_medium.ttf")))
        detail_font = font;
    if (!title_font.openFromFile(FileUtils::resolveDataPath("assets/fonts/BEBAS_NEUE_ZSMALL.ttf")))
        title_font = font;

    // Set Window and Taskbar Icon
    Image appIcon;
    if (FileUtils::safeLoadFromFile(appIcon, "assets/elements/icon.png") ||
        FileUtils::safeLoadFromFile(appIcon, "assets/elements/cinexine_logo.png")) {
        window.setIcon(appIcon.getSize(), appIcon.getPixelsPtr());
    }

    ShowtimeCleanupService::maintainShowtimes(FileUtils::resolveDataPath("data/showtimes.txt"), 6);

    authService = make_unique<AuthService>("../data/users.txt");

    loginScreen = make_unique<LoginScreen>(font, *authService);
    registerScreen = make_unique<RegisterScreen>(font, *authService);
}

bool App::isAdminState(AppState s) {
    return (s >= AppState::ADMIN_DASHBOARD && s <= AppState::ADMIN_CHANGE_PASSWORD);
}

void App::handleStateChange() {
    if (state == previousState) return;

    if (isAdminState(state)) {
        if (!adminScreen) {
            adminScreen = make_unique<AdminScreen>(font, window, state, authService.get());
        }
    }
    previousState = state;
}

void App::resetAfterLogout() {
    authService->logout();
    adminScreen.reset();

    loginScreen = make_unique<LoginScreen>(font, *authService);
    registerScreen = make_unique<RegisterScreen>(font, *authService);

    currentUser = "";
    currentUserEmail = "";
    state = AppState::LOGIN;
    previousState = AppState::LOGIN;

    BaseScreen::clearLogoutFlag();
}

void App::render() {
    window.clear(Color(13, 27, 42));

    if (isAdminState(state)) {
        if (adminScreen) adminScreen->render();
    }
    else if (state == AppState::LOGIN) {
        if (loginScreen) loginScreen->draw(window);
    }
    else if (state == AppState::REGISTER) {
        if (registerScreen) registerScreen->draw(window);
    }

    window.display();
}

void App::run() {
    while (window.isOpen()) {
        bool mousePressed = false;
        Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));

        // 1. Event Polling
        while (auto event = window.pollEvent()) {
            if (event->is<Event::Closed>()) { window.close(); return; }
            if (const auto* press = event->getIf<Event::MouseButtonPressed>()) {
                if (press->button == Mouse::Button::Left) {
                    mousePressed = true;
                    mousePos = window.mapPixelToCoords(press->position);
                }
            }

            if (isAdminState(state)) {
                if (!adminScreen) adminScreen = make_unique<AdminScreen>(font, window, state, authService.get());
                adminScreen->handleEvent(*event);
            }
            else if (state == AppState::LOGIN) {
                if (loginScreen) loginScreen->handleEvent(*event, state, currentUser, currentUserEmail, loginSuccess);
            }
            else if (state == AppState::REGISTER) {
                if (registerScreen) registerScreen->handleEvent(*event, state);
            }
        }

        // 2. Logic Updates
        if (isAdminState(state)) {
            if (adminScreen) adminScreen->update(mousePos, mousePressed, state);
        }
        else if (state == AppState::LOGIN) {
            loginSuccess = false;
            bool loginCompleted = loginScreen->update(mousePos, mousePressed, currentUser, currentUserEmail, state);
            if (loginCompleted && state != AppState::LOGIN) {
                BaseScreen::setLoggedInUser(currentUser, currentUserEmail);
                if (!adminScreen) {
                    adminScreen = make_unique<AdminScreen>(font, window, state, authService.get());
                }
            }
        }
        else if (state == AppState::REGISTER) {
            registerScreen->update(mousePos, mousePressed, state);
        }

        // 3. State Management
        handleStateChange();

        if (BaseScreen::isLogoutRequested()) {
            resetAfterLogout();
            continue;
        }

        // 4. Render
        render();
    }
}