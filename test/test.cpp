#include <gtest/gtest.h>
#include "msvcArxHeader.h"

TEST(AcGeTest, PointComparison) { // acge24 and ept3dar.h
    AcGePoint3d p1(1.0, 2.0, 3.0);
    AcGePoint3d p2(1.0, 2.0, 3.0);

    EXPECT_EQ(p1, p2);
}

TEST(AcDbTest, LineComparison) { // acdb24 ac1st24 acpal AcDs.dll and dbents.h
    AcDbLine line1{AcGePoint3d::kOrigin, AcGePoint3d{100.,0.,0.}};
    AcDbLine line2{AcGePoint3d::kOrigin, AcGePoint3d{100.,0.,0.}};

    EXPECT_EQ(line1.startPoint(), line2.startPoint());
    EXPECT_EQ(line1.endPoint(), line2.endPoint());
}

// TODO create .arx file and run gtest in arx
// TEST(AcDbTest, CreateDatabase) {
//     const AcGePoint3d kStart(AcGePoint3d::kOrigin);
//     const AcGePoint3d kEnd(50., 80., 0.);
//
//     auto pDb {new AcDbDatabase(false, false)};
//     AcDbDatabase db(true, true);
//     AcDbObjectId lineId{AcDbObjectId::kNull};
//     { // add line to database
//         auto pLine { new AcDbLine(kStart, kEnd)};
//         ASSERT_NE(pLine, nullptr);
//
//         AcDbBlockTableRecordPointer pBT {db.currentSpaceId(), AcDb::kForWrite};
//         ASSERT_EQ(pBT.openStatus(), Acad::eOk);
//         ASSERT_EQ(pBT->appendAcDbEntity(lineId, pLine), Acad::eOk);
//     }
//
//     AcDbObjectPointer<AcDbLine>pLine {lineId, AcDb::kForRead};
//     EXPECT_EQ(kStart, pLine->startPoint());
//     EXPECT_EQ(kStart, pLine->endPoint());
// }
