#include "ProjectWriter.h"
#include "../core/document/Document.h"
#include "../core/document/Page.h"
#include "../core/document/Layer.h"
#include "../core/frames/Frame.h"
#include "../core/frames/TextFrame.h"
#include "../core/frames/ImageFrame.h"
#include "../core/frames/ShapeFrame.h"
#include "../core/frames/ColumnFrame.h"
#include "../core/frames/BlockFrame.h"
#include "../core/text/TextModel.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

namespace fklatex {

bool ProjectWriter::write(const Document* doc, const QString& filePath) {
    QByteArray json = toJson(doc);

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }

    file.write(json);
    return true;
}

QJsonObject ProjectWriter::frameToJson(const Frame* frame) {
    QJsonObject obj;
    obj["id"] = frame->id();
    obj["type"] = static_cast<int>(frame->type());

    // Geometry
    QJsonObject geom;
    geom["x"] = frame->geometry().x();
    geom["y"] = frame->geometry().y();
    geom["width"] = frame->geometry().width();
    geom["height"] = frame->geometry().height();
    obj["geometry"] = geom;

    obj["rotation"] = frame->rotation();
    obj["locked"] = frame->isLocked();
    obj["visible"] = frame->isVisible();

    // Type-specific data
    switch (frame->type()) {
        case Frame::Type::Text: {
            const TextFrame* tf = static_cast<const TextFrame*>(frame);
            if (tf->textModel()) {
                obj["text"] = tf->textModel()->plainText();
            }
            QJsonObject inset;
            inset["top"] = tf->inset().top;
            inset["bottom"] = tf->inset().bottom;
            inset["left"] = tf->inset().left;
            inset["right"] = tf->inset().right;
            obj["inset"] = inset;
            break;
        }
        case Frame::Type::Image: {
            const ImageFrame* imgf = static_cast<const ImageFrame*>(frame);
            obj["imagePath"] = imgf->imagePath();
            obj["fittingMode"] = static_cast<int>(imgf->fitMode());
            break;
        }
        case Frame::Type::Shape: {
            const ShapeFrame* sf = static_cast<const ShapeFrame*>(frame);
            obj["shapeType"] = static_cast<int>(sf->shapeType());
            obj["cornerRadius"] = sf->cornerRadius();
            obj["polygonSides"] = sf->polygonSides();
            obj["starPolygon"] = sf->isStarPolygon();
            obj["starInnerRadius"] = sf->starInnerRadius();

            // Stroke
            QJsonObject stroke;
            stroke["width"] = sf->stroke().width;
            stroke["color"] = sf->stroke().color.name(QColor::HexArgb);
            stroke["style"] = static_cast<int>(sf->stroke().style);
            obj["stroke"] = stroke;

            // Fill
            QJsonObject fill;
            fill["type"] = static_cast<int>(sf->fill().type);
            fill["color"] = sf->fill().color.name(QColor::HexArgb);
            fill["gradientEndColor"] = sf->fill().gradientEndColor.name(QColor::HexArgb);
            fill["gradientAngle"] = sf->fill().gradientAngle;
            obj["fill"] = fill;

            // Line endpoints
            QJsonObject lineStart;
            lineStart["x"] = sf->lineStart().x();
            lineStart["y"] = sf->lineStart().y();
            obj["lineStart"] = lineStart;

            QJsonObject lineEnd;
            lineEnd["x"] = sf->lineEnd().x();
            lineEnd["y"] = sf->lineEnd().y();
            obj["lineEnd"] = lineEnd;
            break;
        }
        case Frame::Type::Column: {
            const ColumnFrame* cf = static_cast<const ColumnFrame*>(frame);
            obj["columnCount"] = cf->columnCount();
            obj["columnSeparation"] = cf->columnSeparation();
            QJsonArray widths;
            for (double w : cf->columnWidths()) {
                widths.append(w);
            }
            obj["columnWidths"] = widths;
            break;
        }
        case Frame::Type::Block: {
            const BlockFrame* bf = static_cast<const BlockFrame*>(frame);
            obj["blockType"] = static_cast<int>(bf->blockType());
            obj["title"] = bf->title();
            obj["content"] = bf->content();
            obj["cornerRadius"] = bf->cornerRadius();
            obj["titleBackgroundColor"] = bf->titleBackgroundColor().name(QColor::HexArgb);
            obj["contentBackgroundColor"] = bf->contentBackgroundColor().name(QColor::HexArgb);
            obj["titleTextColor"] = bf->titleTextColor().name(QColor::HexArgb);
            obj["contentTextColor"] = bf->contentTextColor().name(QColor::HexArgb);
            break;
        }
        default:
            break;
    }

    return obj;
}

QByteArray ProjectWriter::toJson(const Document* doc) {
    QJsonObject root;

    // FKLatex header
    QJsonObject fklatex;
    fklatex["version"] = "1.0";
    root["fklatex"] = fklatex;

    // Document
    QJsonObject document;

    // Settings
    QJsonObject settings;
    const DocumentSettings& s = doc->settings();
    QJsonObject pageSize;
    pageSize["width"] = s.pageSize.width();
    pageSize["height"] = s.pageSize.height();
    settings["pageSize"] = pageSize;

    QJsonObject margins;
    margins["top"] = s.margins.top;
    margins["bottom"] = s.margins.bottom;
    margins["left"] = s.margins.left;
    margins["right"] = s.margins.right;
    settings["margins"] = margins;

    settings["documentClass"] = s.documentClass;
    document["settings"] = settings;

    // Layers
    QJsonArray layersArray;
    for (int i = 0; i < doc->layerCount(); ++i) {
        Layer* layer = doc->layer(i);
        QJsonObject layerObj;
        layerObj["id"] = layer->id();
        layerObj["name"] = layer->name();
        layerObj["visible"] = layer->isVisible();
        layerObj["locked"] = layer->isLocked();
        layerObj["color"] = layer->color().name(QColor::HexArgb);
        layersArray.append(layerObj);
    }
    document["layers"] = layersArray;

    // Pages
    QJsonArray pagesArray;
    for (int i = 0; i < doc->pageCount(); ++i) {
        Page* page = doc->page(i);
        QJsonObject pageObj;
        pageObj["pageIndex"] = i;

        QJsonObject pageSizeObj;
        pageSizeObj["width"] = page->pageSize().width();
        pageSizeObj["height"] = page->pageSize().height();
        pageObj["pageSize"] = pageSizeObj;

        // Frames
        QJsonArray framesArray;
        for (Frame* frame : page->frames()) {
            framesArray.append(frameToJson(frame));
        }
        pageObj["frames"] = framesArray;

        pagesArray.append(pageObj);
    }
    document["pages"] = pagesArray;

    root["document"] = document;

    QJsonDocument jsonDoc(root);
    return jsonDoc.toJson(QJsonDocument::Indented);
}

} // namespace fklatex
