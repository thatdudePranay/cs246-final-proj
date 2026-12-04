module;
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <unistd.h>
module xwindow;
import <iostream>;
import <cstdlib>;
import <string>;
import <stdexcept>;

using namespace std;

Xwindow::Xwindow(int width, int height) {
    d = XOpenDisplay(NULL);

    if (d == NULL) {
        throw runtime_error("Cannot open X11 display");
    }

    s = DefaultScreen(d);
    w = XCreateSimpleWindow(d, RootWindow(d, s), 10, 10, width, height, 1, BlackPixel(d, s), WhitePixel(d, s));

    XSelectInput(d, w, ExposureMask | KeyPressMask);
    XMapRaised(d, w);

    gc = XCreateGC(d, w, 0, nullptr);

    // Load and cache fonts once.
    smallFont = XLoadQueryFont(d, "fixed");
    mediumFont = XLoadQueryFont(d, "9x15bold");
    largeFont = XLoadQueryFont(d, "12x24");

    // Set up colours.
    XColor xcolour;
    Colormap cmap;

    const char color_vals[ColourCount][10] = {
        "white", "black", "red", "green", "blue", "cyan", "yellow", "magenta",
        "orange", "brown", "#DCE9D9", "#FAF8ED", "#212827", "#FDD54F",
        "#35473D", "#A73B3A",
        "#C7E5BA", "#C5DFFF", "#F4BFC5", "#F8D5A9",
        "#DDCCF3", "#FFF0AA", "#BEE9E7", "#E6D4BC"
    };

    cmap = DefaultColormap(d, DefaultScreen(d));

    for (int i = 0; i < ColourCount; ++i) {
        if (XParseColor(d, cmap, color_vals[i], &xcolour) && XAllocColor(d, cmap, &xcolour)) {
            colours[i] = xcolour.pixel;
        } else {
            colours[i] = BlackPixel(d, s);
        }
    }

    XSetForeground(d, gc, colours[Black]);

    // Make window non-resizeable.
    XSizeHints hints;
    hints.flags = (USPosition | PSize | PMinSize | PMaxSize);
    hints.height = hints.base_height = hints.min_height = hints.max_height = height;
    hints.width = hints.base_width = hints.min_width = hints.max_width = width;

    XSetNormalHints(d, w, &hints);

    XSynchronize(d, False);
    XFlush(d);
}

Xwindow::~Xwindow() {
    if (smallFont != nullptr) {
        XFreeFont(d, smallFont);
    }
    if (mediumFont != nullptr) {
        XFreeFont(d, mediumFont);
    }
    if (largeFont != nullptr) {
        XFreeFont(d, largeFont);
    }

    XFreeGC(d, gc);
    XCloseDisplay(d);
}

void Xwindow::fillRectangle(int x, int y, int width, int height, int colour) {
    XSetForeground(d, gc, colours[colour]);
    XFillRectangle(d, w, gc, x, y, width, height);
    XSetForeground(d, gc, colours[Black]);
}

void Xwindow::drawString(int x, int y, string msg) {
    drawString(x, y, msg, Black, 12);
}

void Xwindow::drawString(int x, int y, string msg, int colour, int fontSize) {
    XFontStruct *font = smallFont;

    if (fontSize >= 24 && largeFont != nullptr) {
        font = largeFont;
    } else if (fontSize >= 16 && mediumFont != nullptr) {
        font = mediumFont;
    }

    if (font != nullptr) {
        XSetFont(d, gc, font->fid);
    }

    XSetForeground(d, gc, colours[colour]);
    XDrawString(d, w, gc, x, y, msg.c_str(), msg.length());
    XSetForeground(d, gc, colours[Black]);
}

void Xwindow::flush() {
    XFlush(d);
}
