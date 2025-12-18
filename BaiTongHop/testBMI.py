"""
Test file cho BMI_Calculator class.

File này chứa các test case để kiểm thử tính đúng đắn của class BMI_Calculator,
bao gồm 3 test case cơ bản và test với danh sách 10 người dùng ngẫu nhiên.
"""

import unittest
import random
from BMI import BMI_Calculator


class TestBMICalculator(unittest.TestCase):
    """Test class cho BMI_Calculator."""
    
    def test_underweight(self):
        """Test case 1: Kiểm tra phân loại thiếu cân (BMI < 18.5).
        
        Test với người có BMI dưới 18.5, ví dụ: 50kg, 1.80m -> BMI ≈ 15.43
        """
        # Tạo đối tượng với cân nặng và chiều cao tạo ra BMI < 18.5
        calculator = BMI_Calculator(weight=50, height=1.80)
        
        # Kiểm tra BMI tính được phải nhỏ hơn 18.5
        bmi = calculator.calculate_bmi()
        self.assertLess(bmi, 18.5, "BMI phải nhỏ hơn 18.5 cho trường hợp thiếu cân")
        
        # Kiểm tra phân loại phải là "Thiếu cân (Underweight)"
        category = calculator.categorize_body()
        self.assertEqual(category, "Thiếu cân (Underweight)", 
                        "Phân loại phải là 'Thiếu cân (Underweight)'")
        
        print(f"\n✓ Test 1 - Thiếu cân: BMI = {bmi}, Phân loại = {category}")
    
    def test_normal_weight(self):
        """Test case 2: Kiểm tra phân loại bình thường (18.5 <= BMI < 25).
        
        Test với người có BMI trong khoảng bình thường, ví dụ: 70kg, 1.75m -> BMI ≈ 22.86
        """
        # Tạo đối tượng với cân nặng và chiều cao tạo ra BMI trong khoảng bình thường
        calculator = BMI_Calculator(weight=70, height=1.75)
        
        # Tính BMI
        bmi = calculator.calculate_bmi()
        
        # Kiểm tra BMI phải nằm trong khoảng [18.5, 25)
        self.assertGreaterEqual(bmi, 18.5, "BMI phải >= 18.5")
        self.assertLess(bmi, 25, "BMI phải < 25")
        
        # Kiểm tra phân loại phải là "Bình thường (Normal)"
        category = calculator.categorize_body()
        self.assertEqual(category, "Bình thường (Normal)",
                        "Phân loại phải là 'Bình thường (Normal)'")
        
        # Kiểm tra giá trị BMI chính xác (làm tròn đến 2 chữ số)
        self.assertAlmostEqual(bmi, 22.86, places=2, 
                              msg="BMI phải xấp xỉ 22.86")
        
        print(f"\n✓ Test 2 - Bình thường: BMI = {bmi}, Phân loại = {category}")
    
    def test_overweight(self):
        """Test case 3: Kiểm tra phân loại thừa cân/béo phì (BMI >= 25).
        
        Test với người có BMI >= 25, ví dụ: 95kg, 1.70m -> BMI ≈ 32.87 (Béo phì)
        """
        # Tạo đối tượng với cân nặng và chiều cao tạo ra BMI >= 30 (béo phì)
        calculator = BMI_Calculator(weight=95, height=1.70)
        
        # Tính BMI
        bmi = calculator.calculate_bmi()
        
        # Kiểm tra BMI phải >= 30 (béo phì)
        self.assertGreaterEqual(bmi, 30, "BMI phải >= 30 cho trường hợp béo phì")
        
        # Kiểm tra phân loại phải là "Béo phì (Obese)"
        category = calculator.categorize_body()
        self.assertEqual(category, "Béo phì (Obese)",
                        "Phân loại phải là 'Béo phì (Obese)'")
        
        # Test thêm trường hợp thừa cân (25 <= BMI < 30)
        calculator2 = BMI_Calculator(weight=80, height=1.70)
        bmi2 = calculator2.calculate_bmi()
        category2 = calculator2.categorize_body()
        self.assertGreaterEqual(bmi2, 25, "BMI phải >= 25")
        self.assertLess(bmi2, 30, "BMI phải < 30")
        self.assertEqual(category2, "Thừa cân (Overweight)",
                        "Phân loại phải là 'Thừa cân (Overweight)'")
        
        print(f"\n✓ Test 3 - Béo phì: BMI = {bmi}, Phân loại = {category}")
        print(f"✓ Test 3 - Thừa cân: BMI = {bmi2}, Phân loại = {category2}")


def test_random_users():
    """Test với danh sách 10 người dùng ngẫu nhiên.
    
    Tạo 10 người dùng với tên, cân nặng và chiều cao ngẫu nhiên,
    sau đó tính BMI và phân loại cho từng người.
    """
    # Đặt seed để có thể tái hiện kết quả (tùy chọn)
    random.seed(42)
    
    # Danh sách tên ngẫu nhiên
    first_names = ["Nguyễn Văn", "Trần Thị", "Lê Văn", "Phạm Thị", "Hoàng Văn",
                   "Ngô Thị", "Đỗ Văn", "Bùi Thị", "Đinh Văn", "Võ Thị"]
    last_names = ["An", "Bình", "Chi", "Dũng", "Giang",
                  "Hương", "Khoa", "Lan", "Minh", "Nga"]
    
    # Tạo danh sách 10 người dùng
    users = []
    for i in range(10):
        # Kết hợp tên ngẫu nhiên
        full_name = f"{random.choice(first_names)} {random.choice(last_names)}"
        
        # Tạo chiều cao ngẫu nhiên từ 1.50m đến 1.90m (làm tròn 2 chữ số)
        height = round(random.uniform(1.50, 1.90), 2)
        
        # Tạo cân nặng ngẫu nhiên từ 45kg đến 100kg (làm tròn 1 chữ số)
        weight = round(random.uniform(45, 100), 1)
        
        users.append({
            "name": full_name,
            "weight": weight,
            "height": height
        })
    
    print("\n" + "=" * 70)
    print("KIỂM THỬ VỚI DANH SÁCH 10 NGƯỜI DÙNG NGẪU NHIÊN")
    print("=" * 70)
    
    # Test với từng người dùng
    for i, user in enumerate(users, 1):
        calculator = BMI_Calculator(weight=user["weight"], height=user["height"])
        bmi = calculator.calculate_bmi()
        category = calculator.categorize_body()
        
        # In thông tin
        print(f"\n{i}. {user['name']}")
        print(f"   Cân nặng: {user['weight']} kg")
        print(f"   Chiều cao: {user['height']} m")
        print(f"   BMI: {bmi}")
        print(f"   Phân loại: {category}")
        
        # Kiểm tra tính hợp lệ của kết quả
        assert bmi > 0, f"BMI phải lớn hơn 0 cho {user['name']}"
        assert category in ["Thiếu cân (Underweight)", "Bình thường (Normal)",
                           "Thừa cân (Overweight)", "Béo phì (Obese)"], \
               f"Phân loại không hợp lệ cho {user['name']}"
    
    print("\n" + "=" * 70)
    print("✓ Đã kiểm thử thành công với 10 người dùng ngẫu nhiên")
    print("=" * 70)


class TestBMIEdgeCases(unittest.TestCase):
    """Test các trường hợp biên và lỗi."""
    
    def test_invalid_height(self):
        """Test với chiều cao không hợp lệ (<= 0)."""
        with self.assertRaises(ValueError):
            calculator = BMI_Calculator(weight=70, height=0)
            calculator.calculate_bmi()
        
        with self.assertRaises(ValueError):
            calculator = BMI_Calculator(weight=70, height=-1)
            calculator.calculate_bmi()
    
    def test_invalid_weight(self):
        """Test với cân nặng không hợp lệ (< 0)."""
        with self.assertRaises(ValueError):
            calculator = BMI_Calculator(weight=-5, height=1.75)
            calculator.calculate_bmi()


def main():
    """Hàm chính để chạy tất cả các test."""
    print("=" * 70)
    print("BẮT ĐẦU KIỂM THỬ BMI_CALCULATOR")
    print("=" * 70)
    
    # Chạy các unittest test case
    loader = unittest.TestLoader()
    suite = unittest.TestSuite()
    
    # Thêm các test case
    suite.addTests(loader.loadTestsFromTestCase(TestBMICalculator))
    suite.addTests(loader.loadTestsFromTestCase(TestBMIEdgeCases))
    
    # Chạy test suite
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    
    # Chạy test với danh sách người dùng ngẫu nhiên
    test_random_users()
    
    # Tổng kết
    print("\n" + "=" * 70)
    print("KẾT QUẢ KIỂM THỬ:")
    print(f"  - Tests chạy: {result.testsRun}")
    print(f"  - Thành công: {result.testsRun - len(result.failures) - len(result.errors)}")
    print(f"  - Thất bại: {len(result.failures)}")
    print(f"  - Lỗi: {len(result.errors)}")
    print("=" * 70)


if __name__ == "__main__":
    main()
